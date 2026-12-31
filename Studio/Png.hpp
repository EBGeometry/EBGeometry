// SPDX-FileCopyrightText: 2026 Robert Marskar <robert.marskar@sintef.no>
//
// SPDX-License-Identifier: BSD-3-Clause

// A rendered image written as a PNG file, for the studio's final image. The studio links no image library, so the file
// is written here: 8-bit RGB, each row unfiltered, the pixels kept in stored (uncompressed) deflate blocks. Any PNG
// reader takes it; the file is about as large as a PPM image of the same picture.

#ifndef EBGEOMETRY_STUDIO_PNG_HPP
#define EBGEOMETRY_STUDIO_PNG_HPP

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

#include "EBGeometry.hpp"

namespace Png {

// The CRC-32 of a run of bytes, continuing from a_crc (0 to start).
inline uint32_t
crc32(const unsigned char* a_bytes, const std::size_t a_count, const uint32_t a_crc = 0)
{
  uint32_t crc = ~a_crc;

  for (std::size_t i = 0; i < a_count; i++) {
    crc ^= a_bytes[i];

    for (int bit = 0; bit < 8; bit++) {
      crc = (crc >> 1) ^ (0xEDB88320U & (0U - (crc & 1U)));
    }
  }

  return ~crc;
}

// A number appended in big-endian order, as PNG's chunks and zlib's checksum store it.
inline void
appendBig(std::vector<unsigned char>& a_out, const uint32_t a_value)
{
  for (int shift = 24; shift >= 0; shift -= 8) {
    a_out.push_back(static_cast<unsigned char>(a_value >> shift));
  }
}

// A chunk appended: its length, type, data and the CRC of the type and the data.
inline void
appendChunk(std::vector<unsigned char>& a_out, const char* a_type, const std::vector<unsigned char>& a_data)
{
  appendBig(a_out, static_cast<uint32_t>(a_data.size()));

  const std::size_t typeAt = a_out.size();

  a_out.insert(a_out.end(), a_type, a_type + 4);
  a_out.insert(a_out.end(), a_data.begin(), a_data.end());

  appendBig(a_out, crc32(a_out.data() + typeAt, 4 + a_data.size()));
}

// The image as a PNG file's bytes: RGB, 8 bits a channel; empty when its pixels do not fill its size.
inline std::vector<unsigned char>
encode(const EBGeometry::Render::Image& a_image)
{
  std::vector<unsigned char> out;

  const std::size_t width  = a_image.m_width;
  const std::size_t height = a_image.m_height;

  if (width == 0 || height == 0 || a_image.m_pixels.size() < width * height) {
    return out;
  }

  // The rows, each led by its filter (0: none); a pixel is RGBA in one number, red in its high byte.
  std::vector<unsigned char> raw;

  raw.reserve(height * (1 + 3 * width));

  for (std::size_t r = 0; r < height; r++) {
    raw.push_back(0);

    for (std::size_t c = 0; c < width; c++) {
      const uint32_t rgba = a_image.m_pixels[r * width + c];

      raw.push_back(static_cast<unsigned char>(rgba >> 24));
      raw.push_back(static_cast<unsigned char>(rgba >> 16));
      raw.push_back(static_cast<unsigned char>(rgba >> 8));
    }
  }

  // The zlib stream: its header (deflate, a 32 KiB window, no dictionary), stored blocks of at most 65535 bytes, and
  // the Adler-32 checksum of the rows.
  std::vector<unsigned char> data{0x78, 0x01};

  constexpr std::size_t block = 65535;

  for (std::size_t at = 0; at < raw.size(); at += block) {
    const std::size_t count = (raw.size() - at < block) ? raw.size() - at : block;
    const bool        last  = at + count == raw.size();

    data.push_back(last ? 1 : 0);
    data.push_back(static_cast<unsigned char>(count));
    data.push_back(static_cast<unsigned char>(count >> 8));
    data.push_back(static_cast<unsigned char>(~count));
    data.push_back(static_cast<unsigned char>(~count >> 8));
    data.insert(
      data.end(), raw.begin() + static_cast<std::ptrdiff_t>(at), raw.begin() + static_cast<std::ptrdiff_t>(at + count));
  }

  uint32_t a = 1;
  uint32_t b = 0;

  for (const unsigned char byte : raw) {
    a = (a + byte) % 65521U;
    b = (b + a) % 65521U;
  }

  appendBig(data, (b << 16) | a);

  // The signature, the header (size, 8 bits, RGB, deflate, no filter choice, no interlacing), the data, the end.
  const unsigned char signature[] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};

  out.insert(out.end(), signature, signature + sizeof(signature));

  std::vector<unsigned char> header;

  appendBig(header, static_cast<uint32_t>(width));
  appendBig(header, static_cast<uint32_t>(height));
  header.insert(header.end(), {8, 2, 0, 0, 0});

  appendChunk(out, "IHDR", header);
  appendChunk(out, "IDAT", data);
  appendChunk(out, "IEND", {});

  return out;
}

// The image written as a PNG file; whether it was written.
inline bool
write(const EBGeometry::Render::Image& a_image, const std::string& a_path)
{
  const std::vector<unsigned char> bytes = encode(a_image);

  if (bytes.empty()) {
    return false;
  }

  std::ofstream file(a_path, std::ios::binary);

  file.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
  file.close();

  return !file.fail();
}

} // namespace Png

#endif
