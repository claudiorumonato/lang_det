#include <string>
#include <queue>
#include <vector>

#include "utf8.h"
#include "detection.h"

namespace lang_det {

ngrams::extractor::extractor(const std::string &text): textRef_(text){
  iter_ = const_cast<char *>(textRef_.c_str());
  auto endPtr = reinterpret_cast<uintptr_t>(iter_);
  endPtr += textRef_.size();
  end_ = reinterpret_cast<char *>(endPtr);
}

bool ngrams::extractor::good() const {
  return (iter_ != end_);
}

bool ngrams::extractor::advance() {
  if (!good()) {
    return false;
  }
  uint32_t cPoint = utf8::next(iter_, end_);
  codePoints_.push(cPoint);
  return true;
}

ngrams ngrams::extractor::extract() {
  for (size_t i = 0; i < 3; i++) {
    if (!advance()) {
      return { grams1_, grams2_, grams3_ };
    }
  }

  grams1_.push_back({codePoints_.getArray<1>()});
  grams2_.push_back({codePoints_.getArray<2>()});
  grams3_.push_back({codePoints_.getArray<3>()});
  while (advance()) {
    grams1_.push_back({codePoints_.getArray<1>()});
    grams2_.push_back({codePoints_.getArray<2>()});
    grams3_.push_back({codePoints_.getArray<3>()});
  }
  return { grams1_, grams2_, grams3_ };
}

}