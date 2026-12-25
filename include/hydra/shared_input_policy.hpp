#pragma once

#include "hydra/gate_c_protocol.hpp"

#include <cstdint>
#include <optional>

namespace hydra::gatec {

// Decides what one Seat receives from a keyboard or mouse that both running
// Seats share. The focused Seat gets everything. The other Seat gets only
// key/button releases, so nothing stays held down after focus moves away.
inline std::optional<InputEventMessage> sharedInputForSeat(
    const InputEventMessage& message, bool seatHasFocus) noexcept {
    if (seatHasFocus) return message;

    if (message.kind == InputKind::Keyboard) {
        if (message.keyTransition != KeyTransition::Up) return std::nullopt;
        return message;
    }
    if (message.kind != InputKind::Mouse) return std::nullopt;

    // RI_MOUSE_{LEFT,RIGHT,MIDDLE,BUTTON_4,BUTTON_5}_BUTTON_UP
    constexpr std::uint16_t kReleaseFlags =
        0x0002u | 0x0008u | 0x0020u | 0x0080u | 0x0200u;
    auto release = message;
    release.mouseButtonFlags = static_cast<std::uint16_t>(
        message.mouseButtonFlags & kReleaseFlags);
    if (release.mouseButtonFlags == 0u) return std::nullopt;
    release.deltaX = 0;
    release.deltaY = 0;
    release.wheelDelta = 0;
    return release;
}

} // namespace hydra::gatec
