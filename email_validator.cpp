#include "email_validator.h"

#include <cctype>
#include <vector>

namespace mentcare {
namespace {

const std::size_t kMaxEmailLength = 254;
const std::size_t kMaxLocalLength = 64;

bool isAllowedLocalChar(char c) {
    return std::isalnum(static_cast<unsigned char>(c)) ||
           std::string("._%+-").find(c) != std::string::npos;
}

bool isValidLocalPart(const std::string& local) {
    if (local.empty() || local.size() > kMaxLocalLength) return false;
    if (local.front() == '.' || local.back() == '.') return false;
    if (local.find("..") != std::string::npos) return false;
    for (char c : local)
        if (!isAllowedLocalChar(c)) return false;
    return true;
}

bool isValidLabel(const std::string& label) {
    if (label.empty() || label.front() == '-' || label.back() == '-') return false;
    for (char c : label)
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '-') return false;
    return true;
}

std::vector<std::string> splitByDot(const std::string& s) {
    std::vector<std::string> parts;
    std::size_t start = 0, dot;
    while ((dot = s.find('.', start)) != std::string::npos) {
        parts.push_back(s.substr(start, dot - start));
        start = dot + 1;
    }
    parts.push_back(s.substr(start));
    return parts;
}

bool isValidDomain(const std::string& domain) {
    std::vector<std::string> labels = splitByDot(domain);
    if (labels.size() < 2) return false;           // needs at least one dot
    for (const std::string& label : labels)
        if (!isValidLabel(label)) return false;
    return labels.back().size() >= 2;              // TLD length
}

}  // namespace

bool isValidEmail(const std::string& email) {
    if (email.size() > kMaxEmailLength) return false;
    std::size_t at = email.find('@');
    if (at == std::string::npos || at != email.rfind('@')) return false;
    return isValidLocalPart(email.substr(0, at)) &&
           isValidDomain(email.substr(at + 1));
}

}  // namespace mentcare
