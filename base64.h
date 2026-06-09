#pragma once

#include <string>
#include <vector>
#include <cstdint>


std::wstring ConvertToBase64String (const void *from, size_t size);
std::string ConvertToBase64StringU8 (const void* from, size_t size);

void FromBase64String (const std::wstring &from, std::vector<std::uint8_t> &to);
