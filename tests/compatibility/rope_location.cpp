#include "desktop_app.hpp"
#include "../clipboard_sources/external_copy.hpp"
#include "../integration/history_observer.hpp"
#include "persistence/hotkey_settings.hpp"
#include "platform_win/performance_counters.hpp"
#include "platform_win/tray.hpp"
#include "platform_win/workspace_commands.hpp"

namespace {
using namespace workspace_fixture;

void expect_rows(const Desktop& app, const Order& expected) {
    require(until([&] {
        Order rows;
        for (const auto& row : app.frame().rows) rows.push_back(row.first);
        return (GetWindowLongPtrW(app.workspace, GWL_STYLE) & WS_VISIBLE) && rows == expected;
    }), "Unexpected visible ropes after navigation");
}

HWND listener(const Desktop& app) {
    DWORD pid{};
    GetWindowThreadProcessId(app.workspace, &pid);
    return owned_window(pid, L"ClipRope.Listener");
}

void select_tray_icon(HWND owner) {
    SendMessageW(owner, win::Tray::callback, 0, MAKELPARAM(NIN_SELECT, win::Tray::icon_id));
}

void close_during_capture(const wchar_t* exe, const wchar_t* source, bool return_to_main) {
    history_fixture::Directory dir;
    domain::Id other, main_head;
    {
        HistoryStore store(dir.path);
        other = store.create_rope("Work", 5);
        domain::Format text;
        text.standard_id = CF_UNICODETEXT;
        text.bytes = {'M', 0, 0, 0};
        main_head = store.admit("main", {{text}});
        if (!return_to_main) {
            auto preferences = read_card_preferences(store.database());
            preferences.return_to_main_on_close = false;
            save_card_preferences(store.database(), preferences);
        }
    }
    Desktop app(exe, dir.path, true);
    const auto owner = listener(app);
    request(app.workspace, WM_COMMAND, WPARAM(win::WorkspaceCommand::next));
    expect_rows(app, {other});
    if (return_to_main) {
        auto db = history_fixture::observe(dir.path, SQLITE_OPEN_READWRITE);
        exec(db.get(), "CREATE TRIGGER reject_reset BEFORE UPDATE OF active_rope_id ON app_settings "
             "WHEN NEW.active_rope_id='main' BEGIN SELECT RAISE(ABORT, 'fixture reset failure'); END");
        const auto sequence = GetClipboardSequenceNumber();
        request(app.workspace, WM_CLOSE);
        require(until([&] { return app.contains("command failed"); }) && GetClipboardSequenceNumber() == sequence,
                "Failed collector reset changed the clipboard or did not report failure");
        expect_rows(app, {other});
        exec(db.get(), "DROP TRIGGER reject_reset");
    }

    auto db = history_fixture::observe(dir.path, SQLITE_OPEN_READWRITE);
    Transaction hold(db.get());
    probe::ExternalCopy earlier(source, L"normal");
    require(until([&] {
        return request(owner, win::performance_query, WPARAM(win::PerformanceCounter::capture_writing)) != 0;
    }), "Visible copy never entered admission");
    request(app.workspace, WM_CLOSE);
    probe::ExternalCopy later(source, L"second");
    const auto sequence = GetClipboardSequenceNumber();
    const auto clipboard_owner = GetClipboardOwner();
    require(until([&] {
        return request(owner, win::performance_query, WPARAM(win::PerformanceCounter::clipboard_sequence)) == sequence;
    }), "Younger external copy was not observed");
    hold.commit();

    const std::string destination = return_to_main ? "main" : other;
    require(until([&] {
        return !(GetWindowLongPtrW(app.workspace, GWL_STYLE) & WS_VISIBLE) &&
            order(dir.path, other).size() == (return_to_main ? 1u : 2u) &&
            order(dir.path).size() == (return_to_main ? 2u : 1u);
    }) && GetClipboardSequenceNumber() == sequence && GetClipboardOwner() == clipboard_owner,
        "Closing redirected an earlier copy, lost a later copy or replaced the clipboard");
    select_tray_icon(owner);
    expect_rows(app, {destination});
    app.stop();
    require(app.clean_exit, "Desktop did not exit cleanly");
    HistoryStore reopened(dir.path);
    const auto previous = reopened.hanging(other).back();
    const auto next = reopened.hanging(destination).front();
    require(reopened.active_rope() == destination && reopened.hanging("main").back().id == main_head &&
            reopened.begin_text_edit(previous.id).text == sample::text(false) &&
            reopened.begin_text_edit(next.id).text == sample::text(true),
            "Restart lost the collector or the ordered external copies");
}

void close_rebin(const wchar_t* exe, bool overview) {
    history_fixture::Directory dir;
    domain::Id other;
    { HistoryStore store(dir.path); other = store.create_rope("Work", 3); }
    Desktop app(exe, dir.path, true);
    request(app.workspace, WM_COMMAND, WPARAM(win::WorkspaceCommand::next));
    expect_rows(app, {other});
    if (overview) request(app.workspace, WM_COMMAND, WPARAM(win::WorkspaceCommand::overview));
    request(app.workspace, WM_COMMAND, WPARAM(win::WorkspaceCommand::rebin));
    const domain::Id bin = domain::rebin_id;
    expect_rows(app, overview ? Order{bin, other, "main"} : Order{bin});
    const auto sequence = GetClipboardSequenceNumber();
    request(app.workspace, WM_CLOSE);
    require(until([&] { return !(GetWindowLongPtrW(app.workspace, GWL_STYLE) & WS_VISIBLE); }),
            "ReBin did not close");
    select_tray_icon(listener(app));
    expect_rows(app, overview ? Order{"main", bin, other} : Order{"main"});
    if (!overview) {
        request(app.workspace, WM_COMMAND, WPARAM(win::WorkspaceCommand::overview));
        expect_rows(app, {"main", other});
    }
    require(GetClipboardSequenceNumber() == sequence, "Closing or reopening ReBin published a clipboard item");
}
}

int wmain(int argc, wchar_t** argv) {
    if (argc != 3 || !probe::private_station() || FAILED(OleInitialize(nullptr))) return 2;
    int result{};
    try {
        close_during_capture(argv[1], argv[2], true);
        close_during_capture(argv[1], argv[2], false);
        close_rebin(argv[1], false);
        close_rebin(argv[1], true);
    } catch (const std::exception& error) { std::cerr << error.what() << '\n'; result = 1; }
    OleUninitialize();
    return result;
}
