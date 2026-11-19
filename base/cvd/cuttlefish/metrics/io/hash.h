
#include "absl/strings/escaping.h"
#include "absl/strings/string_view.h"
#include "openssl/evp.h"
#include "openssl/hmac.h"

#include "cuttlefish/result/result.h"

Result<std::string> HmacSha256Hex(absl::string_view key,
                                  absl::string_view data) {
  uint8_t digest[EVP_MAX_MD_SIZE];
  unsigned int digest_len = 0;
  CF_EXPECT(HMAC(EVP_sha256(), key.data(), key.size(),
                 reinterpret_cast<const uint8_t*>(data.data()), data.size(),
                 digest, &digest_len) != nullptr);
  return absl::BytesToHexString(
      absl::string_view(reinterpret_cast<const char*>(digest), digest_len));
}
