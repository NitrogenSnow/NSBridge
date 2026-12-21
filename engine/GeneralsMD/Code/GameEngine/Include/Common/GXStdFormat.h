/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#pragma once

// GeneralsX @build OHOS port 20/12/2026 The OHOS libc++ defines
// _LIBCPP_HAS_NO_INCOMPLETE_FORMAT, so its <format> does not expose
// std::format. The OpenAL-Soft tree vendored for this port ships fmt 11.1.1,
// so use that header-only on OHOS while keeping std::format elsewhere.

#if defined(__OHOS__)
#ifndef FMT_HEADER_ONLY
#define FMT_HEADER_ONLY
#endif
#include <fmt/format.h>
#include <fmt/chrono.h>
#define GX_STD_FORMAT fmt::format
#else
#include <format>
#define GX_STD_FORMAT std::format
#endif
