#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <CommonCrypto/CommonCryptor.h>
#include <CommonCrypto/CommonKeyDerivation.h>
#include <CommonCrypto/CommonHMAC.h>
#include <CommonCrypto/CommonDigest.h>

struct UserRecord {
    std::string name;
    uint64_t progress_lo = 0;
    uint64_t progress_hi = 0;
    int last_level = 1;
};

class Users {
public:
    void init();
    std::vector<UserRecord>& all() { return users_; }
    const std::vector<UserRecord>& all() const { return users_; }
    int currentIndex() const { return current_; }
    UserRecord& current() { return users_[current_]; }
    const UserRecord& current() const { return users_[current_]; }
    bool addUser(const std::string& name);
    bool deleteUser(int idx);
    bool selectUser(int idx);
    bool isCompleted(int id) const;
    void markCompleted(int id);
    bool isFinalUnlocked(int id) const;
    bool save() { return saveFile(); }

private:
    std::vector<UserRecord> users_;
    int current_ = 0;
    bool saveFile();
    bool loadFile();

    static constexpr const char* kDataFile = "users.dat";
    static constexpr const char* kBackupFile = "users.dat.bak";
    static constexpr const char* kPassword = "LabirintNDivisionUsersDataKey-2025-v1";

    static void rnd(uint8_t* b, size_t n) { arc4random_buf(b, n); }

    static bool pbkdf2(const char* pw, const std::vector<uint8_t>& salt,
                       uint8_t* out, size_t outLen) {
        return CCKeyDerivationPBKDF(kCCPBKDF2, pw, strlen(pw),
            salt.data(), salt.size(), kCCPRFHmacAlgSHA256, 20000,
            out, outLen) == kCCSuccess;
    }

    static std::vector<uint8_t> hmacSha(const std::vector<uint8_t>& key,
                                        const std::vector<uint8_t>& data) {
        std::vector<uint8_t> out(CC_SHA256_DIGEST_LENGTH);
        CCHmac(kCCHmacAlgSHA256, key.data(), key.size(),
               data.data(), data.size(), out.data());
        return out;
    }

    static bool aesEnc(const std::vector<uint8_t>& key,
                       const std::vector<uint8_t>& iv,
                       const std::vector<uint8_t>& in,
                       std::vector<uint8_t>& out) {
        size_t outLen = 0;
        out.assign(in.size() + kCCBlockSizeAES128, 0);
        auto st = CCCrypt(kCCEncrypt, kCCAlgorithmAES128, kCCOptionPKCS7Padding,
            key.data(), kCCKeySizeAES256, iv.data(),
            in.data(), in.size(), out.data(), out.size(), &outLen);
        if (st != kCCSuccess) { out.clear(); return false; }
        out.resize(outLen);
        return true;
    }

    static bool aesDec(const std::vector<uint8_t>& key,
                       const std::vector<uint8_t>& iv,
                       const std::vector<uint8_t>& in,
                       std::vector<uint8_t>& out) {
        size_t outLen = 0;
        out.assign(in.size() + kCCBlockSizeAES128, 0);
        auto st = CCCrypt(kCCDecrypt, kCCAlgorithmAES128, kCCOptionPKCS7Padding,
            key.data(), kCCKeySizeAES256, iv.data(),
            in.data(), in.size(), out.data(), out.size(), &outLen);
        if (st != kCCSuccess) { out.clear(); return false; }
        out.resize(outLen);
        return true;
    }
};

inline void Users::init() {
    users_.clear(); current_ = 0;
    if (!loadFile()) {
        std::error_code ec;
        if (std::filesystem::exists(kDataFile, ec))
            std::filesystem::rename(kDataFile, kBackupFile, ec);
        UserRecord u; u.name = "Player1"; u.last_level = 1;
        users_.push_back(u); current_ = 0; saveFile();
    }
    if (users_.empty()) {
        UserRecord u; u.name = "Player1"; u.last_level = 1;
        users_.push_back(u); current_ = 0;
    }
    if (current_ < 0 || current_ >= (int)users_.size()) current_ = 0;
}

inline bool Users::addUser(const std::string& name) {
    if (name.empty() || name.size() > 10) return false;
    for (const auto& u : users_) if (u.name == name) return false;
    UserRecord u; u.name = name; u.last_level = 1;
    users_.push_back(u);
    return saveFile();
}

inline bool Users::deleteUser(int idx) {
    if (idx < 0 || idx >= (int)users_.size()) return false;
    if (users_.size() <= 1) return false;
    if (users_[idx].name == "Player1") return false;
    bool was_cur = (idx == current_);
    users_.erase(users_.begin() + idx);
    if (was_cur) current_ = 0; else if (idx < current_) current_--;
    return saveFile();
}

inline bool Users::selectUser(int idx) {
    if (idx < 0 || idx >= (int)users_.size()) return false;
    current_ = idx;
    return saveFile();
}

inline bool Users::isCompleted(int id) const {
    if (id < 0 || id > 99) return false;
    const auto& u = users_[current_];
    if (id < 64) return ((u.progress_lo >> id) & 1ULL) != 0;
    return ((u.progress_hi >> (id - 64)) & 1ULL) != 0;
}

inline void Users::markCompleted(int id) {
    if (id < 0 || id > 99) return;
    auto& u = users_[current_];
    if (id < 64) u.progress_lo |= (1ULL << id);
    else u.progress_hi |= (1ULL << (id - 64));
}

inline bool Users::isFinalUnlocked(int id) const {
    if (id <= 0 || id > 99 || id % 10 != 9) return false;
    int base = (id / 10) * 10;
    for (int i = 0; i < 9; i++) {
        int lid = base + i;
        // lid==0 allowed (Training)
        if (!isCompleted(lid)) return false;
    }
    return true;
}

inline bool Users::saveFile() {
    if (users_.empty()) return false;
    std::string pt = "current|" + users_[current_].name + "\n";
    for (const auto& u : users_) {
        char buf[256];
        std::snprintf(buf, sizeof(buf), "%s|%llu|%llu|%d\n",
            u.name.c_str(), (unsigned long long)u.progress_lo,
            (unsigned long long)u.progress_hi, u.last_level);
        pt += buf;
    }
    std::vector<uint8_t> salt(16), iv(16);
    rnd(salt.data(), salt.size());
    rnd(iv.data(), iv.size());
    uint8_t dk[64];
    if (!pbkdf2(kPassword, salt, dk, sizeof(dk))) return false;
    std::vector<uint8_t> aes_key(dk, dk + 32), mac_key(dk + 32, dk + 64);
    std::vector<uint8_t> pt_b(pt.begin(), pt.end()), ct;
    if (!aesEnc(aes_key, iv, pt_b, ct)) return false;
    const uint8_t magic[8] = {'L','A','B','U','S','R',1,0};
    std::vector<uint8_t> hdr(magic, magic + 8);
    hdr.insert(hdr.end(), salt.begin(), salt.end());
    hdr.insert(hdr.end(), iv.begin(), iv.end());
    uint32_t cl = (uint32_t)ct.size();
    for (int i = 0; i < 4; i++) hdr.push_back((uint8_t)((cl >> (i*8)) & 0xFF));
    std::vector<uint8_t> fm = hdr;
    fm.insert(fm.end(), ct.begin(), ct.end());
    auto mac = hmacSha(mac_key, fm);
    std::ofstream out(kDataFile, std::ios::binary | std::ios::trunc);
    if (!out) return false;
    out.write((const char*)fm.data(), fm.size());
    out.write((const char*)mac.data(), mac.size());
    return !out.fail();
}

inline bool Users::loadFile() {
    std::ifstream in(kDataFile, std::ios::binary);
    if (!in) return false;
    std::vector<uint8_t> buf((std::istreambuf_iterator<char>(in)),
                             std::istreambuf_iterator<char>());
    if (buf.size() < 44 + 32) return false;
    const uint8_t magic[8] = {'L','A','B','U','S','R',1,0};
    if (memcmp(buf.data(), magic, 8) != 0) return false;
    std::vector<uint8_t> salt(buf.begin()+8, buf.begin()+24);
    std::vector<uint8_t> iv(buf.begin()+24, buf.begin()+40);
    uint32_t cl = 0;
    for (int i = 0; i < 4; i++) cl |= ((uint32_t)buf[40+i]) << (i*8);
    if (buf.size() < 44 + cl + 32) return false;
    std::vector<uint8_t> ct(buf.begin()+44, buf.begin()+44+cl);
    std::vector<uint8_t> mac(buf.end()-32, buf.end());
    uint8_t dk[64];
    if (!pbkdf2(kPassword, salt, dk, sizeof(dk))) return false;
    std::vector<uint8_t> aes_key(dk, dk+32), mac_key(dk+32, dk+64);
    std::vector<uint8_t> hdr(buf.begin(), buf.begin()+44);
    std::vector<uint8_t> fm = hdr;
    fm.insert(fm.end(), ct.begin(), ct.end());
    auto comp = hmacSha(mac_key, fm);
    if (comp.size() != mac.size() || memcmp(comp.data(), mac.data(), mac.size()) != 0)
        return false;
    std::vector<uint8_t> pt_b;
    if (!aesDec(aes_key, iv, ct, pt_b)) return false;
    std::string pt(pt_b.begin(), pt_b.end());
    users_.clear(); current_ = 0;
    std::string sel;
    std::istringstream ss(pt);
    std::string line;
    bool first = true;
    while (std::getline(ss, line)) {
        if (first && line.rfind("current|", 0) == 0) {
            sel = line.substr(8); first = false; continue;
        }
        first = false;
        size_t p1 = line.find('|');
        if (p1 == std::string::npos) continue;
        size_t p2 = line.find('|', p1+1);
        if (p2 == std::string::npos) continue;
        size_t p3 = line.find('|', p2+1);
        if (p3 == std::string::npos) continue;
        UserRecord u; u.name = line.substr(0, p1);
        try {
            u.progress_lo = std::stoull(line.substr(p1+1, p2-p1-1));
            u.progress_hi = std::stoull(line.substr(p2+1, p3-p2-1));
            u.last_level = std::stoi(line.substr(p3+1));
        } catch (...) { continue; }
        users_.push_back(u);
    }
    if (users_.empty()) return false;
    if (!sel.empty())
        for (int i = 0; i < (int)users_.size(); i++)
            if (users_[i].name == sel) { current_ = i; break; }
    return true;
}
