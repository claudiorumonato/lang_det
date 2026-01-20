#ifndef LANGDETECTPP_STATS_H
#define LANGDETECTPP_STATS_H

#include <random>

namespace lang_det::util {

    template <typename T>
    class base_dist {
    protected:
        std::default_random_engine generator_;
    public:
        virtual ~base_dist() = default;
        virtual T get() = 0;
    };


    template <typename T>
    class normal_dist final : public base_dist<T> {
    protected:
        std::normal_distribution<T> distribution_;
    public:
        normal_dist(double mean, double std_dev) {
            this->generator_.seed(std::random_device{}());
            distribution_ = std::normal_distribution<T>(mean, std_dev);

        }
        double get() override {
            return distribution_(this->generator_);
        }
    };

    template <typename T>
    class uniform_int_dist : public base_dist<T> {
    protected:
        std::uniform_int_distribution<T> distribution_;
    public:
        uniform_int_dist(const size_t min, const size_t max) {
            this->generator_.seed(std::random_device{}());
            distribution_ = std::uniform_int_distribution(min, max);
        }
        size_t get() override {
            return distribution_(this->generator_);
        }
    };

    class alpha final {
    protected:
        double alpha_, width_;
        normal_dist<double> distribution_;
    public:
        alpha(const double alpha, const double width)
        : alpha_(alpha)
        , width_(width)
        , distribution_(0.0, 1.0) {}

        [[nodiscard]] double get() const { return alpha_; }

        void warble() { alpha_ = alpha_ + (distribution_.get() * width_); }
    };

}

#endif