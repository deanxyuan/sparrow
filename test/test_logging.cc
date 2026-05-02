//
// Copyright 2025 The Sparrow Authors.
// SPDX-License-Identifier: Apache-2.0
//

#include "test/util/testutil.h"

#include <mutex>
#include <thread>
#include <vector>

#include "sparrow/logging.h"

struct LogCapture {
    std::vector<std::string> messages;
    std::vector<int> levels;
    std::mutex mtx;

    static void Callback(int level, const char* msg, void* userdata) {
        auto* self = static_cast<LogCapture*>(userdata);
        std::lock_guard<std::mutex> lock(self->mtx);
        self->messages.push_back(msg);
        self->levels.push_back(level);
    }
};

class LoggingTest : public TestFixture {
protected:
    LogCapture capture_;

    void SetUp() override {
        ::sp::logging::SetLevel(::sp::logging::TRACE);
        ::sp::logging::SetCallback(nullptr, nullptr);
    }
    void TearDown() override {
        ::sp::logging::SetLevel(::sp::logging::TRACE);
        ::sp::logging::SetCallback(nullptr, nullptr);
    }
};

TEST_F(LoggingTest, StreamOutput) {
    ::sp::logging::SetCallback(LogCapture::Callback, &capture_);

    SP_LOG_INFO << "test message " << 42;
    ASSERT_EQ(capture_.messages.size(), 1u);
    ASSERT_NE(capture_.messages[0].find("INFO"), std::string::npos);
    ASSERT_NE(capture_.messages[0].find("test message 42"), std::string::npos);
    ASSERT_EQ(capture_.levels[0], ::sp::logging::INFO);
}

TEST_F(LoggingTest, LevelFiltering) {
    ::sp::logging::SetLevel(::sp::logging::WARN);
    ::sp::logging::SetCallback(LogCapture::Callback, &capture_);

    SP_LOG_DEBUG << "should not appear";
    SP_LOG_INFO << "should not appear";
    SP_LOG_WARN << "should appear";
    SP_LOG_ERROR << "should appear";

    ASSERT_EQ(capture_.messages.size(), 2u);
    ASSERT_EQ(capture_.levels[0], ::sp::logging::WARN);
    ASSERT_EQ(capture_.levels[1], ::sp::logging::ERROR);
}

TEST_F(LoggingTest, GetSetLevel) {
    ASSERT_EQ(::sp::logging::GetLevel(), ::sp::logging::TRACE);
    ::sp::logging::SetLevel(::sp::logging::ERROR);
    ASSERT_EQ(::sp::logging::GetLevel(), ::sp::logging::ERROR);
}

TEST_F(LoggingTest, ThreadSafety) {
    ::sp::logging::SetCallback(LogCapture::Callback, &capture_);

    std::vector<std::thread> threads;
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back([i]() {
            for (int j = 0; j < 50; ++j) {
                SP_LOG_INFO << "thread " << i << " msg " << j;
            }
        });
    }
    for (auto& t : threads) t.join();
    ASSERT_EQ(capture_.messages.size(), 200u);
}

RUN_ALL_TESTS()
