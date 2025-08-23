#include <windows.h>
#include <atomic>
#include <thread>
#include <chrono>

#include "config.hpp"
#include "aim.hpp"

static std::atomic<bool> running{true};

void StartAimThread() {
  std::thread([](){
    while (running && config.running) {
      // Example: check aim key (GetAsyncKeyState) and set some state
      SHORT down = GetAsyncKeyState(VkKeyScanA(config.aim.key)) & 0x8000;
      if (down) {
        // Placeholder: would compute best target and apply smoothing
        // In real implementation, read view angles and write adjusted ones via RPM/WPM
      }
      std::this_thread::sleep_for(std::chrono::milliseconds(4));
    }
  }).detach();
}