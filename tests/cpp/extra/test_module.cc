/*
 * Licensed to the Apache Software Foundation (ASF) under one
 * or more contributor license agreements.  See the NOTICE file
 * distributed with this work for additional information
 * regarding copyright ownership.  The ASF licenses this file
 * to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance
 * with the License.  You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing,
 * software distributed under the License is distributed on an
 * "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
 * KIND, either express or implied.  See the License for the
 * specific language governing permissions and limitations
 * under the License.
 */
#include <gtest/gtest.h>
#include <tvm/ffi/extra/module.h>
#include <tvm/ffi/function.h>

#include <cstdint>
#include <type_traits>

namespace {

using namespace tvm::ffi;

class OptionalFunctionModule final : public ModuleObj {
 public:
  const char* kind() const final { return "optional_function_test"; }

  Optional<Function> GetFunction(const String& name) final {
    if (name == "answer") {
      return Function::FromTyped([]() -> int64_t { return 42; });
    }
    return std::nullopt;
  }
};

static_assert(std::is_same_v<decltype(std::declval<OptionalFunctionModule>().GetFunction(
                                 std::declval<const String&>())),
                             Optional<Function>>);

TEST(Module, OptionalFunctionLookup) {
  Module module(make_object<OptionalFunctionModule>());

  Optional<Function> answer = module->GetFunction("answer");
  ASSERT_TRUE(answer.has_value());
  EXPECT_EQ(answer.value()().cast<int64_t>(), 42);

  EXPECT_FALSE(module->GetFunction("missing").has_value());
  EXPECT_FALSE(module->GetFunction("missing", true).has_value());
}

}  // namespace
