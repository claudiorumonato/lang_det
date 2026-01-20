#ifndef LANGDETECTPP_H
#define LANGDETECTPP_H

#include <unordered_map>
#include <string>
#include <memory>
#include <vector>
#include <array>
#include <map>

namespace lang_det {

    typedef uint32_t gram_data_t;

    typedef double   gram_weight_t;

    template<int N> struct n_gram : std::array<gram_data_t,N> {};

    template<int N> struct n_grams : std::vector<n_gram<N>> {};

    typedef std::array<size_t, 3>   words_t;

    struct detect_opts {
        double conv_thresh=0.99999;
        size_t base_freq=10000;
        size_t iter_max=1000;
    };

    struct hash_n_gram {

        static void combine(std::size_t& seed, const gram_data_t& value) {
            seed ^= value + 0x9e3779b97f4a7c15 + (seed << 6) + (seed >> 2);
        }

        // Hasher ricorsivo per tuple
        template<size_t I, int N>
        struct hash_n_gram_impl_ {
            std::size_t operator()(const std::array<gram_data_t, N>& t) const {
                std::size_t seed = hash_n_gram_impl_<I - 1, N>{}(t);
                combine(seed, std::hash<gram_data_t>{}(std::get<I>(t)));
                return seed;
            }
        };

        template<int N>
        struct hash_n_gram_impl_<0, N> {
            std::size_t operator()(const std::array<gram_data_t, N>& t) const {
                return std::hash<gram_data_t>{}(std::get<0>(t));
            }
        };

        // Hasher "pubblico"
        template<int N>
        std::size_t operator()(const n_gram<N>& t) const {
            return hash_n_gram_impl_<N - 1, N>{}(t);
        }
    };

    template<int N, typename T>
    struct n_grams_map_t : std::unordered_map<n_gram<N>,T,hash_n_gram> {};

    template<int N>
    struct n_grams_count : n_grams_map_t<N, gram_data_t> {};

    template<int N>
    struct n_grams_weight : n_grams_map_t<N, std::vector<gram_weight_t>> {};

/** Data types

    N = 1,2,3

    gram_data_t                 N-Gram value type
    gram_weight_t               N-Gram weight type
    struct n_gram<N>            N-Gram
    struct n_grams<N>           N-Gram vector
    struct n_grams_count<N>     N-Gram value map
    struct n_grams_weight<N>    N-Gram weight map
    words_t                     N-Grams words counter
    struct detect_opts          Detection options
*/

    class language {
    protected:
        std::string lang_{};
        std::string name_{};
        n_grams_count<1> grams1_{};
        n_grams_count<2> grams2_{};
        n_grams_count<3> grams3_{};
        words_t word_n_{};

        template<size_t N>
        static void index_grams(size_t index, size_t count, const words_t &words, const n_grams_count<N> &grams, n_grams_weight<N> &weights);

        bool load(std::istream& is);

    public:

        struct group : std::unordered_map<std::string,std::shared_ptr<language>> {
            n_grams_weight<1> weights_1;
            n_grams_weight<2> weights_2;
            n_grams_weight<3> weights_3;
        };

        [[nodiscard]] const std::string &code() const;

        [[nodiscard]] const std::string &name() const;

        static std::shared_ptr<group> load(const std::string& ngrams_dir);

    private:

        static void reindex(group *grp);
    };

    class detector {
    public:

        class session;

        [[nodiscard]] std::string detect(const std::string&, const detect_opts& opts ={}) const;

        [[nodiscard]] std::vector<std::string> get_languages() const;

        [[nodiscard]] const std::string& language_name(const std::string& lang) const;

        static std::shared_ptr<detector> load(const std::string& model_path);

    protected:

        std::shared_ptr<language::group> pProfiles_;

        explicit detector(std::shared_ptr<language::group>);

        [[nodiscard]] static std::string detect(const std::string &text, const std::shared_ptr<language::group>& group, const detect_opts& opts);
    };

    [[nodiscard]] inline const std::string &language::code() const { return lang_; }

    [[nodiscard]] inline const std::string &language::name() const { return name_; }

    template<size_t N>
    void language::index_grams(const size_t index, const size_t count, const words_t& words, const n_grams_count<N> &grams, n_grams_weight<N> &weights) {
        for (auto &elem: grams) {
            auto found = weights.find(elem.first);
            double elemScore = ((gram_weight_t) elem.second) / ((gram_weight_t) std::get<N-1>(words));
            if (found == weights.end()) {
                std::vector<gram_weight_t> langRow;
                langRow.reserve(count);
                for (size_t j = 0; j < count; j++)
                    langRow.push_back(0.0);
                langRow[index] = elemScore;
                weights.insert(std::make_pair(elem.first, langRow));
            } else {
                found->second[index] = elemScore;
            }
        }
    }

} // langdetectpp

#endif