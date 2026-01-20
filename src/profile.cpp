#include <lang_det.h>

#include <array>
#include <filesystem>
#include <fstream>
#include <memory>
#include <ostream>
#include <iostream>
#include <sstream>

using namespace std;

namespace lang_det {

    void language::reindex(group* grp) {

        grp->weights_1.clear();
        grp->weights_2.clear();
        grp->weights_3.clear();

        const size_t profileCount = grp->size();
        int i = 0;
        for (const auto& p : *grp) {
            const auto currentProfile = p.second;
            index_grams<1>(i, profileCount, currentProfile->word_n_, currentProfile->grams1_, grp->weights_1);
            index_grams<2>(i, profileCount, currentProfile->word_n_, currentProfile->grams2_, grp->weights_2);
            index_grams<3>(i, profileCount, currentProfile->word_n_, currentProfile->grams3_, grp->weights_3);
            ++i;
        }
    }

    std::shared_ptr<language::group> language::load(const std::string& ngrams_dir) {
        if (!std::filesystem::exists(ngrams_dir))
            return nullptr;
        std::vector<std::string> files;
        auto base_path = std::filesystem::canonical(ngrams_dir);
        if (std::filesystem::is_directory(base_path)) {
            for (const auto& entry : filesystem::directory_iterator(base_path)) {
                if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                    files.push_back(entry.path().string());
                }
            }
        } else if (ngrams_dir.find(".txt") == ngrams_dir.length() - 4) {
            files.push_back(std::filesystem::canonical(ngrams_dir).string());
        }

        auto group = std::make_shared<language::group>();

        for (const auto& file_path : files) {
            if (std::ifstream ifs(file_path); ifs.is_open()) {
                while (ifs.good()) {
                    if (const auto profile = std::make_shared<language>()) {
                        if (!profile->load(ifs))
                            break;
                        if (group->find(profile->code()) != group->end()) {
                            std::cout << "Replacing language " << profile->code() << std::endl;
                            group->erase(profile->code());
                        }
                        group->operator[](profile->code()) = profile;
                    }
                }
                ifs.close();
            } else {
                std::cerr << "Unable to read file " << file_path << std::endl;
            }
        }

        reindex(group.get());
        return group;
    }

    bool language::load(std::istream& is) {

        if (is.eof() || is.bad())
            return false;

        std::string line;
        std::stringstream buf;
        if (!std::getline(is, line))
            return false;
        buf.str(line);

        buf >> lang_;
        name_ = buf.str().substr(lang_.length() + 1);
        if (name_[0]=='\"' && name_[name_.length()-1]==name_[0])
            name_ = name_.substr(1, name_.size() - 2);

        if (!std::getline(is, line))
            return false;
        buf.str(line);

        buf >> std::get<0>(word_n_);
        buf >> std::get<1>(word_n_);
        buf >> std::get<2>(word_n_);

        grams1_.clear();
        grams2_.clear();
        grams3_.clear();

        int gram_dim = 0;
        std::array<uint32_t,3> temp{};
        do {
            ++gram_dim;
            if (!std::getline(is, line))
                return false;
            const int n_grams = std::stoi(line);
            int i = 0;
            size_t c;
            while (i < n_grams && std::getline(is, line)) {
                buf.clear();
                buf.str(line);
                buf >> c;
                buf >> temp[0];
                if (gram_dim > 1) {
                    buf >> temp[1];
                    if (gram_dim > 2) {
                        buf >> temp[2];
                        grams3_.insert(std::make_pair<n_gram<3>,int>({ temp[0], temp[1], temp[2] }, (int) c));
                    } else {
                        grams2_.insert(std::make_pair<n_gram<2>,int>({temp[0], temp[1]}, (int) c));
                    }
                } else {
                    grams1_.insert(std::make_pair<n_gram<1>,int>({ temp[0] }, (int) c));
                }
                ++ i;
            }
        } while (gram_dim < 3);
        return true;
    }

} // langdetectpp::profiles