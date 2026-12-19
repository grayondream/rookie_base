#pragma once

#include <cassert>
#include <functional>
#include <optional>
#include <type_traits>
#include <utility>

#include "error/status.h"

namespace rookie::base {

template <typename T>
class [[nodiscard]] Result {
private:
    template <typename U>
    struct IsResult : std::false_type {};

    template <typename U>
    struct IsResult<Result<U>> : std::true_type {};

    template <typename U>
    static inline constexpr bool is_result_v = IsResult<std::decay_t<U>>::value;

public:
    Result(const T& value) : value_(value) {}
    Result(T&& value) : value_(std::move(value)) {}

    // Failure construction requires a non-ok Status; the assertion catches misuse in debug.
    Result(Status status) : status_(std::move(status)) {
        assert(!status_.ok());
    }

    Result(const Result&) = default;
    Result(Result&&) noexcept(std::is_nothrow_move_constructible_v<T>) = default;
    Result& operator=(const Result&) = default;
    Result& operator=(Result&&) noexcept(std::is_nothrow_move_assignable_v<T>) = default;

    [[nodiscard]] bool ok() const noexcept {
        return value_.has_value();
    }

    [[nodiscard]] const T& value() const& {
        assert(ok());
        return *value_;
    }

    [[nodiscard]] T& value() & {
        assert(ok());
        return *value_;
    }

    [[nodiscard]] T&& value() && {
        assert(ok());
        return std::move(*value_);
    }

    [[nodiscard]] const T& operator*() const& {
        return value();
    }

    [[nodiscard]] T& operator*() & {
        return value();
    }

    [[nodiscard]] T&& operator*() && {
        return std::move(*this).value();
    }

    [[nodiscard]] const T* operator->() const {
        return &value();
    }

    [[nodiscard]] T* operator->() {
        return &value();
    }

    [[nodiscard]] const Status& status() const& noexcept {
        return status_;
    }

    [[nodiscard]] Status&& status() && noexcept {
        return std::move(status_);
    }

    template <typename U>
    [[nodiscard]] T value_or(U&& fallback) const& {
        return ok() ? *value_ : static_cast<T>(std::forward<U>(fallback));
    }

    template <typename U>
    [[nodiscard]] T value_or(U&& fallback) && {
        return ok() ? std::move(*value_) : static_cast<T>(std::forward<U>(fallback));
    }

    // Transforms the contained value; failures propagate unchanged.
    template <typename F>
    [[nodiscard]] auto map(F&& fn) const& -> Result<std::invoke_result_t<F, const T&>> {
        if (!ok()) {
            return status_;
        }
        return std::invoke(std::forward<F>(fn), *value_);
    }

    template <typename F>
    [[nodiscard]] auto map(F&& fn) && -> Result<std::invoke_result_t<F, T&&>> {
        if (!ok()) {
            return status_;
        }
        return std::invoke(std::forward<F>(fn), std::move(*value_));
    }

    // Chains another fallible step; the callable must return Result<U>.
    template <typename F>
    [[nodiscard]] auto and_then(F&& fn) const& -> std::invoke_result_t<F, const T&> {
        using Next = std::invoke_result_t<F, const T&>;
        static_assert(is_result_v<Next>, "and_then callable must return Result<U>");
        if (!ok()) {
            return status_;
        }
        return std::invoke(std::forward<F>(fn), *value_);
    }

    template <typename F>
    [[nodiscard]] auto and_then(F&& fn) && -> std::invoke_result_t<F, T&&> {
        using Next = std::invoke_result_t<F, T&&>;
        static_assert(is_result_v<Next>, "and_then callable must return Result<U>");
        if (!ok()) {
            return status_;
        }
        return std::invoke(std::forward<F>(fn), std::move(*value_));
    }

private:
    std::optional<T> value_{};
    Status status_{};
};

}  // namespace rookie::base
