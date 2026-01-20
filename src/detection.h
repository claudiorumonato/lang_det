#ifndef LANGDETECTPP_DETECTION_H
#define LANGDETECTPP_DETECTION_H

#include <lang_det.h>
#include "stats.h"
#include "circle_array.h"

namespace lang_det {

    class ngrams {

        std::vector<n_gram<1>> grams1_;
        std::vector<n_gram<2>> grams2_;
        std::vector<n_gram<3>> grams3_;
        util::uniform_int_dist<size_t> grams1_dist_;
        util::uniform_int_dist<size_t> grams2_dist_;
        util::uniform_int_dist<size_t> grams3_dist_;

    public:

        class extractor;

        ngrams(
            const std::vector<n_gram<1>> &grams1,
            const std::vector<n_gram<2>> &grams2,
            const std::vector<n_gram<3>> &grams3
        )
        : grams1_(grams1)
        , grams2_(grams2)
        , grams3_(grams3)
        , grams1_dist_(0, grams1_.size() - 1)
        , grams2_dist_(0, grams2_.size() - 1)
        , grams3_dist_(0, grams3_.size() - 1)
        {}

        const n_gram<1>& randomGram1() { return grams1_[grams1_dist_.get()]; }

        const n_gram<2>& randomGram2() { return grams2_[grams2_dist_.get()]; }

        const n_gram<3>& randomGram3() { return grams3_[grams3_dist_.get()]; }
    };

    class ngrams::extractor {
    protected:

        char *iter_ {nullptr};
        char *end_ {nullptr};
        const std::string &textRef_;
        circle_array<uint32_t, 3> codePoints_{};
        n_grams<1> grams1_;
        n_grams<2> grams2_;
        n_grams<3> grams3_;
        bool advance();

    public:

        explicit extractor(const std::string &text);

        [[nodiscard]] bool good() const;

        ngrams extract();
    };

    class detector::session {
    protected:

        ngrams &ngrams_;
        std::vector<gram_weight_t> scores_;
        std::shared_ptr<language::group> group_;

        util::uniform_int_dist<size_t> ngram_len_dist_ {1, 3};
        util::alpha alpha_ {0.5, 0.05};

        std::vector<gram_weight_t> run_trial();

        [[nodiscard]] std::string get_best_score() const;

        std::vector<gram_weight_t>* random_scores_or_null();

    public:

        session(const std::shared_ptr<language::group>& group, ngrams& input);

        std::string get_language(const detect_opts& opts);
    };

} // langdetectpp::detection

#endif