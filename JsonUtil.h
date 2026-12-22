#ifndef JSON_UTIL_H_INCLUDED
#define JSON_UTIL_H_INCLUDED

#include <sstream>
#include <string>
#include <vector>
#include "Song.h"

namespace json {

inline std::string escape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b";  break;
            case '\f': out += "\\f";  break;
            case '\n': out += "\\n";  break;
            case '\r': out += "\\r";  break;
            case '\t': out += "\\t";  break;
            default:   out += c;      break;
        }
    }
    return out;
}

inline std::string str(const std::string& s) {
    return "\"" + escape(s) + "\"";
}

inline std::string song(const Song& s) {
    std::ostringstream os;
    os << "{\"id\":" << s.ID
       << ",\"title\":" << str(s.title)
       << ",\"artist\":" << str(s.artist)
       << ",\"plays\":" << s.plays << "}";
    return os.str();
}

inline std::string songList(const std::vector<Song*>& songs) {
    std::ostringstream os;
    os << "[";
    for (size_t i = 0; i < songs.size(); i++) {
        if (i > 0) os << ",";
        os << song(*songs[i]);
    }
    os << "]";
    return os.str();
}

inline std::string songValueList(const std::vector<Song>& songs) {
    std::ostringstream os;
    os << "[";
    for (size_t i = 0; i < songs.size(); i++) {
        if (i > 0) os << ",";
        os << song(songs[i]);
    }
    os << "]";
    return os.str();
}

inline std::string stringList(const std::vector<std::string>& items) {
    std::ostringstream os;
    os << "[";
    for (size_t i = 0; i < items.size(); i++) {
        if (i > 0) os << ",";
        os << str(items[i]);
    }
    os << "]";
    return os.str();
}

// Extract argument at `index` from webview's JSON array payload (e.g. ["playSong", 3])
inline std::string argString(const std::string& req, size_t index) {
    size_t pos = req.find('[');
    if (pos == std::string::npos) return "";
    pos++;

    for (size_t cur = 0; pos < req.size(); cur++) {
        while (pos < req.size() && (req[pos] == ' ' || req[pos] == '\t' || req[pos] == ',')) pos++;
        if (pos >= req.size() || req[pos] == ']') return "";

        if (req[pos] == '"') {
            pos++;
            std::string val;
            while (pos < req.size() && req[pos] != '"') {
                if (req[pos] == '\\' && pos + 1 < req.size()) {
                    pos++;
                    switch (req[pos]) {
                        case 'n': val += '\n'; break;
                        case 'r': val += '\r'; break;
                        case 't': val += '\t'; break;
                        default:  val += req[pos]; break;
                    }
                } else {
                    val += req[pos];
                }
                pos++;
            }
            if (pos < req.size()) pos++;
            if (cur == index) return val;
        } else {
            size_t start = pos;
            while (pos < req.size() && req[pos] != ',' && req[pos] != ']') pos++;
            if (cur == index) {
                std::string token = req.substr(start, pos - start);
                while (!token.empty() && token.back() == ' ') token.pop_back();
                return token;
            }
        }
    }
    return "";
}

inline int argInt(const std::string& req, size_t index, int fallback = -1) {
    std::string val = argString(req, index);
    if (val.empty()) return fallback;
    try {
        return std::stoi(val);
    } catch (...) {
        return fallback;
    }
}

} // namespace json

#endif // JSON_UTIL_H_INCLUDED
