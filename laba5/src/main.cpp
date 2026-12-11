#include <iostream>
#include <memory>
#include <string>

// Adapter
class MediaPlayer {
public:
    virtual ~MediaPlayer() = default;
    virtual void play(const std::string& file) const = 0;
};

// Adapter
class LegacyAudioPlayer {
public:
    void playWav(const std::string& filename) const {
        std::cout << "Playing WAV via legacy engine: " << filename << "\n";
    }
};

// Adapter
class AudioPlayerAdapter : public MediaPlayer {
private:
    LegacyAudioPlayer legacyPlayer;

public:
    void play(const std::string& file) const override {
        legacyPlayer.playWav(file);
    }
};

// Bridge
class MessageChannel {
public:
    virtual ~MessageChannel() = default;
    virtual void send(const std::string& text) const = 0;
};

// Bridge
class EmailChannel : public MessageChannel {
public:
    void send(const std::string& text) const override {
        std::cout << "[Email] " << text << "\n";
    }
};

// Bridge
class SmsChannel : public MessageChannel {
public:
    void send(const std::string& text) const override {
        std::cout << "[SMS] " << text << "\n";
    }
};

// Bridge
class Notification {
protected:
    std::unique_ptr<MessageChannel> channel;

public:
    explicit Notification(std::unique_ptr<MessageChannel> ch)
        : channel(std::move(ch)) {}
    virtual ~Notification() = default;
    virtual void notify(const std::string& message) const = 0;
};

// Bridge
class AlertNotification : public Notification {
public:
    using Notification::Notification;

    void notify(const std::string& message) const override {
        channel->send("ALERT: " + message);
    }
};

// Proxy
class AudioStream {
public:
    virtual ~AudioStream() = default;
    virtual std::string readChunk() = 0;
};

// Proxy
class RealAudioStream : public AudioStream {
private:
    std::string trackId;
    bool loaded = false;

    void loadFromRemote() {
        std::cout << "Loading remote stream for " << trackId << "...\n";
        loaded = true;
    }

public:
    explicit RealAudioStream(const std::string& id) : trackId(id) {}

    std::string readChunk() override {
        if (!loaded) {
            loadFromRemote();
        }
        return "PCM_DATA[" + trackId + "]";
    }
};

// Proxy
class CachedAudioProxy : public AudioStream {
private:
    std::string trackId;
    std::unique_ptr<RealAudioStream> realStream;
    std::string cachedChunk;

public:
    explicit CachedAudioProxy(const std::string& id) : trackId(id) {}

    std::string readChunk() override {
        if (cachedChunk.empty()) {
            if (!realStream) {
                realStream = std::make_unique<RealAudioStream>(trackId);
            }
            cachedChunk = realStream->readChunk();
        } else {
            std::cout << "Serving cached chunk for " << trackId << "\n";
        }
        return cachedChunk;
    }
};

int main() {
    std::unique_ptr<MediaPlayer> player = std::make_unique<AudioPlayerAdapter>();
    player->play("track01.wav");

    AlertNotification emailAlert(std::make_unique<EmailChannel>());
    emailAlert.notify("Disk space low");

    AlertNotification smsAlert(std::make_unique<SmsChannel>());
    smsAlert.notify("Server restarted");

    CachedAudioProxy stream("ALBUM_42_TRACK_1");
    std::cout << stream.readChunk() << "\n";
    std::cout << stream.readChunk() << "\n";

    return 0;
}
