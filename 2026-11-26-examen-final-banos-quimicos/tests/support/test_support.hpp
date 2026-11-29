#pragma once

#include <algorithm>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "ports/DateSource.hpp"
#include "domain/DomainError.hpp"
#include "ports/Logger.hpp"
#include "ports/Message.hpp"

namespace qbgotec::test {

class SpyMessage : public Message {
public:
    std::vector<Notification> sent;

    void send(const Notification& notification) override {
        sent.push_back(notification);
    }

    bool has(NotificationEvent event) const {
        return std::any_of(sent.begin(), sent.end(), [event](const Notification& item) {
            return item.event == event;
        });
    }

    int count(NotificationEvent event) const {
        return static_cast<int>(std::count_if(
            sent.begin(), sent.end(), [event](const Notification& item) {
                return item.event == event;
            }));
    }

    const Notification* find(NotificationEvent event) const {
        for (const Notification& item : sent) {
            if (item.event == event) {
                return &item;
            }
        }
        return nullptr;
    }
};

class SpyLogger : public Logger {
public:
    std::vector<std::string> events;

    void log(const std::string& event) override {
        events.push_back(event);
    }

    bool contains(const std::string& text) const {
        return std::any_of(events.begin(), events.end(),
                           [&text](const std::string& event) {
                               return event.find(text) != std::string::npos;
                           });
    }

    int countContaining(const std::string& text) const {
        return static_cast<int>(std::count_if(
            events.begin(), events.end(), [&text](const std::string& event) {
                return event.find(text) != std::string::npos;
            }));
    }
};

class FakeDateSource : public DateSource {
public:
    explicit FakeDateSource(Date today) : today_(today) {}

    Date today() const override { return today_; }
    void setToday(const Date& today) { today_ = today; }

private:
    Date today_;
};

template <typename Function>
void expectCode(Function&& function, const std::string& code) {
    try {
        function();
        FAIL() << "Se esperaba DomainError " << code;
    } catch (const DomainError& error) {
        EXPECT_EQ(error.code(), code);
    }
}

}  // namespace qbgotec::test
