#ifndef MENTCARE_EMAIL_VALIDATOR_H
#define MENTCARE_EMAIL_VALIDATOR_H

#include <string>

namespace mentcare {

// Returns true if `email` is a syntactically valid e-mail address.
bool isValidEmail(const std::string& email);

}  // namespace mentcare

#endif
