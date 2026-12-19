

#include <Geode/Geode.hpp>
#include <Geode/loader/GameEvent.hpp>
#include <Geode/loader/SettingV3.hpp>

#include <Windows.h>

using namespace geode::prelude;

#ifdef _WIN32

namespace {
    bool isFullscreen = false;
    RECT savedRect{};
    LONG_PTR savedStyle = 0;
    LONG_PTR savedExStyle = 0;
    bool savedWindow = false;

    void toggleWindowMode() {
        auto* view = cocos2d::CCEGLView::get();

        if (!view || !view->getWindow()) {
            log::warn("Windowed F11: window not found.");
            return;
        }

        HWND hwnd = nullptr;

EnumWindows([](HWND window, LPARAM lParam) -> BOOL {
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);

    if (processId == GetCurrentProcessId() && IsWindowVisible(window)) {
        *reinterpret_cast<HWND*>(lParam) = window;
        return FALSE;
    }

    return TRUE;
}, reinterpret_cast<LPARAM>(&hwnd));

        if (!hwnd || !IsWindow(hwnd)) {
            log::warn("Windowed F11: invalid HWND.");
            return;
        }

        if (!isFullscreen) {
            if (!GetWindowRect(hwnd, &savedRect)) return;

            savedStyle = GetWindowLongPtr(hwnd, GWL_STYLE);
            savedExStyle = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
            savedWindow = true;

            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);

            HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
            if (!GetMonitorInfo(monitor, &mi)) return;

            SetWindowLongPtr(hwnd, GWL_STYLE,
                (savedStyle & ~WS_OVERLAPPEDWINDOW) | WS_POPUP);

            SetWindowPos(hwnd, HWND_TOPMOST,
                mi.rcMonitor.left,
                mi.rcMonitor.top,
                mi.rcMonitor.right - mi.rcMonitor.left,
                mi.rcMonitor.bottom - mi.rcMonitor.top,
                SWP_FRAMECHANGED | SWP_NOOWNERZORDER);

            isFullscreen = true;
        }
        else {
            if (!savedWindow) return;

            SetWindowLongPtr(hwnd, GWL_STYLE, savedStyle);
            SetWindowLongPtr(hwnd, GWL_EXSTYLE, savedExStyle);

            SetWindowPos(hwnd, HWND_NOTOPMOST,
                savedRect.left,
                savedRect.top,
                savedRect.right - savedRect.left,
                savedRect.bottom - savedRect.top,
                SWP_FRAMECHANGED | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);

            isFullscreen = false;
        }
    }
}

$on_game(Loaded) {
    listenForKeybindSettingPresses(
        "toggle-window",
        [](Keybind const&, bool down, bool repeat, double) {
            if (!down || repeat) return;
            toggleWindowMode();
        }
    );
}

#else

$on_mod(Loaded) {
    log::warn("Windowed F11 currently supports Windows only.");
}

#endif
