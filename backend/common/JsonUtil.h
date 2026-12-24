/**
 * ============================================================================
 * SmartIndex - File/Contact Indexing and Smart Search System
 * File:        backend/common/JsonUtil.h
 * Team:        Group 10, Aurora University (Shared Common Utility)
 * Purpose:     Lightweight, dependency-free C++17 JSON parser and serializer
 *              for REST API responses and persistent local file storage.
 * Algorithms:  Recursive descent JSON parser, RFC-8259 string escaping.
 * ============================================================================
 */

#ifndef SMARTINDEX_JSONUTIL_H
#define SMARTINDEX_JSONUTIL_H

#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace smartindex {

struct JsonValue {
    enum class Type { Null, Bool, Number, String, Array, Object };

    Type type = Type::Null;
    bool boolVal = false;
    double numVal = 0.0;
    std::string str;
    std::vector<JsonValue> arr;
    std::vector<std::pair<std::string, JsonValue>> obj;

    JsonValue() : type(Type::Null) {}
    JsonValue(std::nullptr_t) : type(Type::Null) {}
    JsonValue(bool b) : type(Type::Bool), boolVal(b) {}
    JsonValue(int n) : type(Type::Number), numVal(static_cast<double>(n)) {}
    JsonValue(long n) : type(Type::Number), numVal(static_cast<double>(n)) {}
    JsonValue(long long n) : type(Type::Number), numVal(static_cast<double>(n)) {}
    JsonValue(size_t n) : type(Type::Number), numVal(static_cast<double>(n)) {}
    JsonValue(double n) : type(Type::Number), numVal(n) {}
    JsonValue(const char* s) : type(Type::String), str(s ? s : "") {}
    JsonValue(const std::string& s) : type(Type::String), str(s) {}
    JsonValue(std::string&& s) : type(Type::String), str(std::move(s)) {}

    static JsonValue object() {
        JsonValue v;
        v.type = Type::Object;
        return v;
    }

    static JsonValue array() {
        JsonValue v;
        v.type = Type::Array;
        return v;
    }

    bool isNull() const { return type == Type::Null; }
    bool isBool() const { return type == Type::Bool; }
    bool isNumber() const { return type == Type::Number; }
    bool isString() const { return type == Type::String; }
    bool isArray() const { return type == Type::Array; }
    bool isObject() const { return type == Type::Object; }

    void push(const JsonValue& v) {
        if (type != Type::Array) {
            type = Type::Array;
            arr.clear();
        }
        arr.push_back(v);
    }

    void set(const std::string& key, const JsonValue& val) {
        if (type != Type::Object) {
            type = Type::Object;
            obj.clear();
        }
        for (auto& kv : obj) {
            if (kv.first == key) {
                kv.second = val;
                return;
            }
        }
        obj.emplace_back(key, val);
    }

    bool has(const std::string& key) const {
        if (type != Type::Object) return false;
        for (const auto& kv : obj) {
            if (kv.first == key) return true;
        }
        return false;
    }

    const JsonValue& get(const std::string& key) const {
        static const JsonValue nullVal;
        if (type != Type::Object) return nullVal;
        for (const auto& kv : obj) {
            if (kv.first == key) return kv.second;
        }
        return nullVal;
    }

    std::string getString(const std::string& key, const std::string& fallback = "") const {
        const JsonValue& v = get(key);
        return v.isString() ? v.str : fallback;
    }

    double getNumber(const std::string& key, double fallback = 0.0) const {
        const JsonValue& v = get(key);
        return v.isNumber() ? v.numVal : fallback;
    }

    bool getBool(const std::string& key, bool fallback = false) const {
        const JsonValue& v = get(key);
        return v.isBool() ? v.boolVal : fallback;
    }

    static std::string escapeString(const std::string& s) {
        std::ostringstream oss;
        for (unsigned char c : s) {
            switch (c) {
                case '\"': oss << "\\\""; break;
                case '\\': oss << "\\\\"; break;
                case '\b': oss << "\\b"; break;
                case '\f': oss << "\\f"; break;
                case '\n': oss << "\\n"; break;
                case '\r': oss << "\\r"; break;
                case '\t': oss << "\\t"; break;
                default:
                    if (c < 0x20) {
                        oss << "\\u" << std::hex << std::setw(4) << std::setfill('0') << static_cast<int>(c) << std::dec;
                    } else {
                        oss << static_cast<char>(c);
                    }
            }
        }
        return oss.str();
    }

    std::string dump(int indent = 0, int depth = 0) const {
        std::ostringstream oss;
        auto writeIndent = [&](int d) {
            if (indent > 0) {
                for (int i = 0; i < d * indent; ++i) oss << ' ';
            }
        };

        switch (type) {
            case Type::Null:
                oss << "null";
                break;
            case Type::Bool:
                oss << (boolVal ? "true" : "false");
                break;
            case Type::Number:
                if (std::isfinite(numVal)) {
                    double intpart = 0.0;
                    if (std::modf(numVal, &intpart) == 0.0 && std::fabs(numVal) < 1e15) {
                        oss << static_cast<long long>(numVal);
                    } else {
                        oss << std::setprecision(6) << numVal;
                    }
                } else {
                    oss << "0";
                }
                break;
            case Type::String:
                oss << '\"' << escapeString(str) << '\"';
                break;
            case Type::Array:
                if (arr.empty()) {
                    oss << "[]";
                } else {
                    oss << "[";
                    if (indent > 0) oss << "\n";
                    for (size_t i = 0; i < arr.size(); ++i) {
                        writeIndent(depth + 1);
                        oss << arr[i].dump(indent, depth + 1);
                        if (i + 1 < arr.size()) oss << ",";
                        if (indent > 0) oss << "\n";
                    }
                    writeIndent(depth);
                    oss << "]";
                }
                break;
            case Type::Object:
                if (obj.empty()) {
                    oss << "{}";
                } else {
                    oss << "{";
                    if (indent > 0) oss << "\n";
                    for (size_t i = 0; i < obj.size(); ++i) {
                        writeIndent(depth + 1);
                        oss << '\"' << escapeString(obj[i].first) << "\":" << (indent > 0 ? " " : "");
                        oss << obj[i].second.dump(indent, depth + 1);
                        if (i + 1 < obj.size()) oss << ",";
                        if (indent > 0) oss << "\n";
                    }
                    writeIndent(depth);
                    oss << "}";
                }
                break;
        }
        return oss.str();
    }
};

class JsonParser {
public:
    explicit JsonParser(const std::string& input) : src_(input), pos_(0) {}

    JsonValue parse() {
        skipWs();
        JsonValue val = parseValue();
        skipWs();
        if (pos_ != src_.size()) {
            throw std::runtime_error("Unexpected trailing characters in JSON");
        }
        return val;
    }

    static bool tryParse(const std::string& input, JsonValue& out, std::string& err) {
        try {
            JsonParser parser(input);
            out = parser.parse();
            return true;
        } catch (const std::exception& e) {
            err = e.what();
            return false;
        }
    }

private:
    const std::string& src_;
    size_t pos_;

    void skipWs() {
        while (pos_ < src_.size() && std::isspace(static_cast<unsigned char>(src_[pos_]))) {
            ++pos_;
        }
    }

    char peek() const {
        if (pos_ >= src_.size()) throw std::runtime_error("Unexpected end of JSON input");
        return src_[pos_];
    }

    JsonValue parseValue() {
        skipWs();
        char c = peek();
        if (c == '{') return parseObject();
        if (c == '[') return parseArray();
        if (c == '\"') return JsonValue(parseString());
        if (c == 't') return parseLiteral("true", JsonValue(true));
        if (c == 'f') return parseLiteral("false", JsonValue(false));
        if (c == 'n') return parseLiteral("null", JsonValue(nullptr));
        if (c == '-' || std::isdigit(static_cast<unsigned char>(c))) return parseNumber();
        throw std::runtime_error(std::string("Invalid JSON character: ") + c);
    }

    JsonValue parseLiteral(const char* lit, const JsonValue& val) {
        size_t len = std::char_traits<char>::length(lit);
        if (src_.compare(pos_, len, lit) != 0) {
            throw std::runtime_error("Invalid JSON literal");
        }
        pos_ += len;
        return val;
    }

    std::string parseString() {
        if (peek() != '\"') throw std::runtime_error("Expected '\"'");
        ++pos_;
        std::string out;
        while (pos_ < src_.size()) {
            char c = src_[pos_++];
            if (c == '\"') return out;
            if (c == '\\') {
                if (pos_ >= src_.size()) throw std::runtime_error("Unterminated escape sequence");
                char e = src_[pos_++];
                switch (e) {
                    case '\"': out.push_back('\"'); break;
                    case '\\': out.push_back('\\'); break;
                    case '/': out.push_back('/'); break;
                    case 'b': out.push_back('\b'); break;
                    case 'f': out.push_back('\f'); break;
                    case 'n': out.push_back('\n'); break;
                    case 'r': out.push_back('\r'); break;
                    case 't': out.push_back('\t'); break;
                    case 'u': {
                        if (pos_ + 4 > src_.size()) throw std::runtime_error("Invalid unicode escape");
                        std::string hex = src_.substr(pos_, 4);
                        pos_ += 4;
                        unsigned int code = 0;
                        std::istringstream iss(hex);
                        iss >> std::hex >> code;
                        if (code < 0x80) {
                            out.push_back(static_cast<char>(code));
                        } else if (code < 0x800) {
                            out.push_back(static_cast<char>(0xC0 | (code >> 6)));
                            out.push_back(static_cast<char>(0x80 | (code & 0x3F)));
                        } else {
                            out.push_back(static_cast<char>(0xE0 | (code >> 12)));
                            out.push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3F)));
                            out.push_back(static_cast<char>(0x80 | (code & 0x3F)));
                        }
                        break;
                    }
                    default: throw std::runtime_error("Unknown escape sequence");
                }
            } else {
                out.push_back(c);
            }
        }
        throw std::runtime_error("Unterminated JSON string");
    }

    JsonValue parseNumber() {
        size_t start = pos_;
        if (src_[pos_] == '-') ++pos_;
        while (pos_ < src_.size() && std::isdigit(static_cast<unsigned char>(src_[pos_]))) ++pos_;
        if (pos_ < src_.size() && src_[pos_] == '.') {
            ++pos_;
            while (pos_ < src_.size() && std::isdigit(static_cast<unsigned char>(src_[pos_]))) ++pos_;
        }
        if (pos_ < src_.size() && (src_[pos_] == 'e' || src_[pos_] == 'E')) {
            ++pos_;
            if (pos_ < src_.size() && (src_[pos_] == '+' || src_[pos_] == '-')) ++pos_;
            while (pos_ < src_.size() && std::isdigit(static_cast<unsigned char>(src_[pos_]))) ++pos_;
        }
        double val = std::stod(src_.substr(start, pos_ - start));
        return JsonValue(val);
    }

    JsonValue parseArray() {
        ++pos_; // skip '['
        JsonValue arr = JsonValue::array();
        skipWs();
        if (peek() == ']') {
            ++pos_;
            return arr;
        }
        while (true) {
            arr.push(parseValue());
            skipWs();
            char c = peek();
            if (c == ']') {
                ++pos_;
                return arr;
            }
            if (c != ',') throw std::runtime_error("Expected ',' or ']' in array");
            ++pos_;
        }
    }

    JsonValue parseObject() {
        ++pos_; // skip '{'
        JsonValue obj = JsonValue::object();
        skipWs();
        if (peek() == '}') {
            ++pos_;
            return obj;
        }
        while (true) {
            skipWs();
            std::string key = parseString();
            skipWs();
            if (peek() != ':') throw std::runtime_error("Expected ':' in object");
            ++pos_;
            JsonValue val = parseValue();
            obj.set(key, val);
            skipWs();
            char c = peek();
            if (c == '}') {
                ++pos_;
                return obj;
            }
            if (c != ',') throw std::runtime_error("Expected ',' or '}' in object");
            ++pos_;
        }
    }
};

} // namespace smartindex

#endif // SMARTINDEX_JSONUTIL_H
