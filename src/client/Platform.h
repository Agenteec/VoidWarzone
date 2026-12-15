#pragma once

#include <string>

namespace vw::client {

bool systemShare();
void shareText(const std::string& title, const std::string& text);
std::string takeJoinLink();
std::string inviteLink(const std::string& code);
// short haptic tick for a pressed UI button (Android only)
void hapticTap();

} // namespace vw::client
