#pragma once
/// @file global_menu_exporter.hpp
/// @brief Sovereign D-Bus Global Menu exporter (com.canonical.dbusmenu + com.canonical.AppMenu.Registrar)
///        directly over raw libdbus (dbus-1). Zero GLib/GTK dependencies.

#include "config/schema.hpp"

#include <atomic>
#include <cstdint>
#include <mutex>
#include <thread>
#include <vector>

namespace vater::ui {

struct GlobalMenuToggleState {
    bool bidi_enabled{true};
    bool ligatures{true};
    bool crt_effect{false};
    bool preview_open{false};

    [[nodiscard]] bool operator==(const GlobalMenuToggleState& o) const noexcept {
        return bidi_enabled == o.bidi_enabled &&
               ligatures == o.ligatures &&
               crt_effect == o.crt_effect &&
               preview_open == o.preview_open;
    }
};

class GlobalMenuExporter {
public:
    GlobalMenuExporter() = default;
    ~GlobalMenuExporter();

    GlobalMenuExporter(const GlobalMenuExporter&) = delete;
    GlobalMenuExporter& operator=(const GlobalMenuExporter&) = delete;

    /// Connects to the session D-Bus, exports /com/canonical/menu, and registers with AppMenu.Registrar.
    void start(const GlobalMenuToggleState& initial_state);

    /// Unregisters and stops the background D-Bus worker thread cleanly.
    void stop();

    /// Updates toggle checkmarks (emits com.canonical.dbusmenu.LayoutUpdated when changed).
    void sync_toggle_state(const GlobalMenuToggleState& state);

    /// Drains queued menu item activations on the main GUI thread.
    [[nodiscard]] std::vector<config::Action> take_pending_actions();

private:
    void worker_loop();

    std::atomic<bool> running_{false};
    std::atomic<bool> layout_dirty_{false};
    std::thread worker_;

    std::mutex state_mu_;
    GlobalMenuToggleState toggles_{};
    uint32_t revision_{1};
    std::vector<config::Action> pending_actions_;
};

} // namespace vater::ui

