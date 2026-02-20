#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <unordered_map>

class INotificationChannel {
public:
    virtual void sendNotification(const std::string& message) = 0;
    virtual ~INotificationChannel() {}
};

class EmailChannel : public INotificationChannel {
public:
    void sendNotification(const std::string& message) override {
        std::cout << "Sending Email: " << message << std::endl;
    }
};

class SMSChannel : public INotificationChannel {
public:
    void sendNotification(const std::string& message) override {
        std::cout << "Sending SMS: " << message << std::endl;
    }
};

class PushChannel : public INotificationChannel {
public:
    void sendNotification(const std::string& message) override {
        std::cout << "Sending Push Notification: " << message << std::endl;
    }
};

class NotificationFactory {
public:
    static std::unique_ptr<INotificationChannel> createChannel(const std::string& type) {
        if (type == "Email") return std::make_unique<EmailChannel>();
        if (type == "SMS") return std::make_unique<SMSChannel>();
        if (type == "Push") return std::make_unique<PushChannel>();
        return nullptr;
    }
};

class UserPreferences {
public:
    void enableChannel(const std::string& user, const std::string& channel) {
        preferences[user].push_back(channel);
    }

    const std::vector<std::string>& getChannels(const std::string& user) {
        return preferences[user];
    }

private:
    std::unordered_map<std::string, std::vector<std::string>> preferences;
};

class NotificationManager {
public:
    NotificationManager(UserPreferences& prefs) : userPrefs(prefs) {}

    void notify(const std::string& user, const std::string& message) {
        const auto& channels = userPrefs.getChannels(user);
        for (const auto& ch : channels) {
            auto channel = NotificationFactory::createChannel(ch);
            if (channel) channel->sendNotification(message);
        }
    }

private:
    UserPreferences& userPrefs;
};

class Event {
public:
    Event(NotificationManager& mgr, const std::string& user) : manager(mgr), username(user) {}

    void trigger(const std::string& message) {
        manager.notify(username, message);
    }

private:
    NotificationManager& manager;
    std::string username;
};

int main() {
    UserPreferences prefs;
    prefs.enableChannel("Donia", "Email");
    prefs.enableChannel("Donia", "SMS");

    NotificationManager manager(prefs);

    Event event(manager, "Donia");
    event.trigger("Welcome to the Notification System!");

    return 0;
}
