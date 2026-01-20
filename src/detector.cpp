#include <fstream>
#include <iostream>
#include <memory>
#include <string>

#include "detection.h"

namespace lang_det {

    detector::detector(std::shared_ptr<language::group> pProfGroup): pProfiles_(std::move(pProfGroup)) {}

    std::string detector::detect(const std::string &text, const detect_opts& opts) const {
        return detect(text, pProfiles_, opts);
    }

    std::shared_ptr<detector> detector::load(const std::string& model_path) {
        auto group = language::load(model_path);
        std::shared_ptr<detector> pDetector(new detector(group));
        return pDetector;
    }

    std::vector<std::string> detector::get_languages() const {
        std::vector<std::string> languages;
        for (const auto& prof : *pProfiles_)
            languages.push_back(prof.first);
        return languages;
    }

    std::string detector::detect(const std::string &text, const std::shared_ptr<language::group>& group, const detect_opts& opts) {
        ngrams::extractor extractor(text);
        auto extracted = extractor.extract();
        return session(group, extracted).get_language(opts);
    }

    const std::string& detector::language_name(const std::string& lang) const {
        const auto it = pProfiles_->find(lang);
        static const std::string unknown = "UNKNOWN";
        return it != pProfiles_->end() ? it->second->name() : unknown;
    }
}