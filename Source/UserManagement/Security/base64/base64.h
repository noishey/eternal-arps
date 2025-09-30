#pragma once

/// @brief Base64 decoder for base64 url variant.
/// @return Number of bytes on success or -1 on failure.
long
base64_decode(const char* in, unsigned long inlen, unsigned char* out, unsigned long maxoutlen);
