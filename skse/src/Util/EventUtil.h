#pragma once

namespace EventUtil {
    template <typename... Ts>
    void invokeListeners(std::vector<std::function<void(Ts...)>>& listeners, Ts... args) {
        for (std::function<void(Ts...)>& listener : listeners) {
            listener(args...);
        }
    }

    // for listener lists that can get new listeners from other threads while they are being invoked
    // the lock has to be the same one that is held when registering listeners
    template <typename... Ts>
    void invokeListeners(std::mutex& lock, std::vector<std::function<void(Ts...)>>& listeners, Ts... args) {
        std::vector<std::function<void(Ts...)>> listenersCopy;
        {
            std::unique_lock<std::mutex> listenerLock(lock);
            listenersCopy = listeners;
        }
        invokeListeners(listenersCopy, args...);
    }
}