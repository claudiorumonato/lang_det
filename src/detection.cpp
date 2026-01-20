#include <vector>
#include "detection.h"

using namespace std;
using lang_det::util::uniform_int_dist;
using lang_det::util::alpha;
using lang_det::language;

namespace lang_det {

static detect_opts detect_defaults;

detector::session::session(const shared_ptr<language::group>& group, ngrams &extracted)
: group_(group), ngrams_(extracted) {
    for (size_t i = 0; i < group_->size(); i++)
        scores_.push_back(0.0);
}

std::string detector::session::get_best_score() const {
  double maxScore = 0.0;
  auto it = group_->begin();
  auto it_max = group_->end();
  for (const auto& score : scores_) {
    if (score > maxScore) {
      maxScore = score;
      it_max = it;
    }
    ++it;
  }
  return it_max != group_->end() ? it_max->first : "";
}

std::string detector::session::get_language(const detect_opts& opts) {
  constexpr size_t numTrials = 7;
  for (size_t trialN = 0; trialN < numTrials; trialN++) {
    alpha_.warble();
    auto probs = run_trial();
    for (size_t j = 0; j < scores_.size(); j++) {
      auto divisor = static_cast<double>(trialN);
      if (divisor <= 0) {
        divisor = 1.0;
      }
      double toAdd = (probs[j] / divisor);
      scores_[j] += toAdd;
    }
  }
  return get_best_score();
}

std::vector<double>* detector::session::random_scores_or_null() {
  const auto ngLen = ngram_len_dist_.get();
  vector<double> *langWordScores = nullptr;
  if (ngLen == 1) {
    const auto ng = ngrams_.randomGram1();
    const auto found = group_->weights_1.find(ng);
    if (found != group_->weights_1.end()) {
      langWordScores = &found->second;
    }
  } else if (ngLen == 2) {
    const auto ng = ngrams_.randomGram2();
    const auto found = group_->weights_2.find(ng);
    if (found != group_->weights_2.end()) {
      langWordScores = &found->second;
    }
  } else if (ngLen == 3) {
    const auto ng = ngrams_.randomGram3();
    const auto found = group_->weights_3.find(ng);
    if (found != group_->weights_3.end()) {
      langWordScores = &found->second;
    }
  }
  return langWordScores;
}


std::vector<gram_weight_t> detector::session::run_trial() {
  vector<double> probs;
  double startingProb = 1.0 / (double) group_->size();
  for (size_t i = 0; i < group_->size(); i++) {
    probs.push_back(startingProb);
  }
  for (size_t i = 0;; i++) {
    const gram_weight_t weight = alpha_.get() / detect_defaults.base_freq;
    auto langWordScores = random_scores_or_null();
    if (langWordScores != nullptr) {
      for (size_t k = 0; k < langWordScores->size(); k++) {
        probs[k] *= (weight + langWordScores->at(k));
      }
    }

    if (i % 5 == 0) {
      double maxp = 0.0;
      double sump = 0.0;
      for (auto &elem: probs) {
        sump += elem;
      }
      for (size_t j = 0; j < probs.size(); j++) {
        double p = probs[j] / sump;
        if (maxp < p) {
          maxp = p;
        }
        probs[j] = p;
      }
      if (maxp > detect_defaults.conv_thresh || i >= detect_defaults.iter_max) {
        break;
      }
    }
  }
  return probs;
}



} // langdetectpp::detection