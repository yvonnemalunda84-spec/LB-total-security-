// LB SECURITY - APP | wraps the LOCKDOWN / UNLOCK module v6.0
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

bool autoProtectData = true; // Enable real-time protection
bool systemLocked = false;
const std::string UNLOCK_PIN = "1234"; // demo PIN - change it

// ---------- original module (page 2) ----------
void showLockdownScreen() {
    std::cout << "[SECURITY] System Locked - Unauthorized Access Blocked"
              << std::endl;
    std::cout << "[STATUS] Data Protected" << std::endl;
}

void showUnlockScreen() {
    std::cout << "[SECURITY] System Unlocked - Access Restored"
              << std::endl;
}

bool backupProtectedFiles(const fs::path& src, const fs::path& dst) {
    if (!autoProtectData) return false;
    try {
        fs::copy_file(src, dst, fs::copy_options::overwrite_existing);
        std::cout << "[BACKUP] Backup Complete -> " << dst << std::endl;
        return true;
    } catch (const fs::filesystem_error& e) {
        std::cout << "[ERROR] Backup Failed: " << e.what() << std::endl;
        return false;
    }
}

// ---------- app ----------
void printMenu() {
    std::cout << "\n=== LB SECURITY V6 ===\n"
              << "State: " << (systemLocked ? "LOCKED" : "UNLOCKED")
              << " | Real-time protection: "
              << (autoProtectData ? "ON" : "OFF") << "\n"
              << "1) Lock system\n"
              << "2) Unlock system (PIN)\n"
              << "3) Backup a file\n"
              << "4) Toggle real-time protection\n"
              << "0) Exit\n> ";
}

int main() {
    std::string choice;
    while (true) {
        printMenu();
        if (!std::getline(std::cin, choice)) break;

        if (choice == "1") {
            systemLocked = true;
            showLockdownScreen();
        } else if (choice == "2") {
            if (!systemLocked) { std::cout << "[INFO] Already unlocked\n"; continue; }
            std::string pin;
            std::cout << "Enter PIN: ";
            std::getline(std::cin, pin);
            if (pin == UNLOCK_PIN) {
                systemLocked = false;
                showUnlockScreen();
            } else {
                std::cout << "[SECURITY] Wrong PIN - Access Denied\n";
            }
        } else if (choice == "3") {
            if (systemLocked) { std::cout << "[SECURITY] Unlock first\n"; continue; }
            std::string src, dst;
            std::cout << "Source file: ";
            std::getline(std::cin, src);
            std::cout << "Backup to: ";
            std::getline(std::cin, dst);
            if (!autoProtectData)
                std::cout << "[INFO] Backup skipped - protection is OFF\n";
            backupProtectedFiles(src, dst);
        } else if (choice == "4") {
            autoProtectData = !autoProtectData;
            std::cout << "[STATUS] Real-time protection "
                      << (autoProtectData ? "ON" : "OFF") << "\n";
        } else if (choice == "0") {
            std::cout << "Goodbye.\n";
            break;
        } else {
            std::cout << "[INFO] Unknown option\n";
        }
    }
    return 0;
}
