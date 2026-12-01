// Copyright 2026 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "base/strings/string_number_conversions.h"

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

#include <limits>
#include <string>
#include <string_view>

#include "gtest/gtest.h"

namespace base {
namespace {

TEST(StringNumberConversionsTest, StringToUint) {
  static constexpr struct {
    std::string_view input;
    unsigned int output;
    bool success;
  } kCases[] = {
      {"0", 0u, true},
      {"42", 42u, true},
      {"+42", 42u, true},
      {"+0", 0u, true},
      {"09", 9u, true},
      {"2147483647", static_cast<unsigned int>(INT_MAX), true},
      {"4294967295", UINT_MAX, true},
      {"-1", 0u, false},
      {"-0", 0u, false},
      {" -1", 0u, false},
      {"\t -1", 0u, false},
      {"-42", 0u, false},
      {"-1000000000", 0u, false},
      {"-2147483648", 0u, false},
      {"-2147483649", 0u, false},
      {"-99999999999999999999", 0u, false},
      {"-", 0u, false},
      {"--123", 0u, false},
      {"-+123", 0u, false},
      {"+-123", 0u, false},
      {"", 0u, false},
      {" 42", 42u, false},
      {"42 ", 42u, false},
      {"4294967296", UINT_MAX, false},
      {"99999999999999999999", UINT_MAX, false},
  };

  for (const auto& test_case : kCases) {
    SCOPED_TRACE(test_case.input);
    // Initialize to a non-matching value to verify StringToUint writes output.
    unsigned int output = test_case.output == 0u ? 1u : 0u;
    EXPECT_EQ(test_case.success, StringToUint(test_case.input, &output));
    EXPECT_EQ(test_case.output, output);
  }
}

TEST(StringNumberConversionsTest, StringToUint64) {
  static constexpr struct {
    std::string_view input;
    uint64_t output;
    bool success;
  } kCases[] = {
      {"0", 0u, true},
      {"42", 42u, true},
      {"+42", 42u, true},
      {"+0", 0u, true},
      {"09", 9u, true},
      {"9223372036854775807",
       static_cast<uint64_t>(std::numeric_limits<int64_t>::max()),
       true},
      {"9223372036854775808", UINT64_C(9223372036854775808), true},
      {"18446744073709551615", std::numeric_limits<uint64_t>::max(), true},
      {"-1", 0u, false},
      {"-0", 0u, false},
      {" -1", 0u, false},
      {"\t -1", 0u, false},
      {"-42", 0u, false},
      {"-1000000000", 0u, false},
      {"-2147483648", 0u, false},
      {"-9223372036854775808", 0u, false},
      {"-99999999999999999999", 0u, false},
      {"-", 0u, false},
      {"--123", 0u, false},
      {"-+123", 0u, false},
      {"+-123", 0u, false},
      {"", 0u, false},
      {" 42", 42u, false},
      {"42 ", 42u, false},
      {"18446744073709551616", std::numeric_limits<uint64_t>::max(), false},
      {"99999999999999999999", std::numeric_limits<uint64_t>::max(), false},
  };

  for (const auto& test_case : kCases) {
    SCOPED_TRACE(test_case.input);
    uint64_t output = test_case.output == 0u ? 1u : 0u;
    EXPECT_EQ(test_case.success, StringToUint64(test_case.input, &output));
    EXPECT_EQ(test_case.output, output);
  }
}

TEST(StringNumberConversionsTest, StringToSizeT) {
  static constexpr struct {
    std::string_view input;
    size_t output;
    bool success;
  } kCases[] = {
      {"0", 0u, true},
      {"42", 42u, true},
      {"+42", 42u, true},
      {"+0", 0u, true},
      {"09", 9u, true},
      {"-1", 0u, false},
      {"-0", 0u, false},
      {" -1", 0u, false},
      {"\t -1", 0u, false},
      {"-42", 0u, false},
      {"-1000000000", 0u, false},
      {"-2147483648", 0u, false},
      {"-99999999999999999999", 0u, false},
      {"-", 0u, false},
      {"--123", 0u, false},
      {"-+123", 0u, false},
      {"+-123", 0u, false},
      {"", 0u, false},
      {" 42", 42u, false},
      {"42 ", 42u, false},
      {"999999999999999999999999", std::numeric_limits<size_t>::max(), false},
  };

  for (const auto& test_case : kCases) {
    SCOPED_TRACE(test_case.input);
    size_t output = test_case.output == 0u ? 1u : 0u;
    EXPECT_EQ(test_case.success, StringToSizeT(test_case.input, &output));
    EXPECT_EQ(test_case.output, output);
  }

  const size_t size_t_max = std::numeric_limits<size_t>::max();
  const std::string size_t_max_string = std::to_string(size_t_max);
  size_t output = 0u;
  EXPECT_TRUE(StringToSizeT(size_t_max_string, &output));
  EXPECT_EQ(size_t_max, output);
}

TEST(StringNumberConversionsTest, StringToInt) {
  static constexpr struct {
    std::string_view input;
    int output;
    bool success;
  } kCases[] = {
      {"0", 0, true},
      {"-0", 0, true},
      {"42", 42, true},
      {"+42", 42, true},
      {"-42", -42, true},
      {"2147483647", INT_MAX, true},
      {"-2147483648", INT_MIN, true},
      {"2147483648", INT_MAX, false},
      {"-2147483649", INT_MIN, false},
      {" -42", -42, false},
      {"", 0, false},
      {"-", 0, false},
  };

  for (const auto& test_case : kCases) {
    SCOPED_TRACE(test_case.input);
    int output = test_case.output == 0 ? 1 : 0;
    EXPECT_EQ(test_case.success, StringToInt(test_case.input, &output));
    EXPECT_EQ(test_case.output, output);
  }
}

TEST(StringNumberConversionsTest, StringToInt64) {
  static constexpr struct {
    std::string_view input;
    int64_t output;
    bool success;
  } kCases[] = {
      {"0", 0, true},
      {"-0", 0, true},
      {"42", 42, true},
      {"+42", 42, true},
      {"-42", -42, true},
      {"9000000000", INT64_C(9000000000), true},
      {"-9000000000", INT64_C(-9000000000), true},
      {"9223372036854775807", std::numeric_limits<int64_t>::max(), true},
      {"-9223372036854775808", std::numeric_limits<int64_t>::min(), true},
      {"9223372036854775808", std::numeric_limits<int64_t>::max(), false},
      {"-9223372036854775809", std::numeric_limits<int64_t>::min(), false},
      {" -9000000000", INT64_C(-9000000000), false},
      {"", 0, false},
      {"-", 0, false},
  };

  for (const auto& test_case : kCases) {
    SCOPED_TRACE(test_case.input);
    int64_t output = test_case.output == 0 ? 1 : 0;
    EXPECT_EQ(test_case.success, StringToInt64(test_case.input, &output));
    EXPECT_EQ(test_case.output, output);
  }
}

}  // namespace
}  // namespace base
