#include "../Logger/Logger.hpp"
#include "../Components/Colours.hpp"
#include "../Components/Characters.hpp"
#include <string>
#include <type_traits>
#include <utility>
#include <cstdint>
#include <format>
#include <functional>
#include <unordered_map>

struct TotalTestResult {
    int passed{};
    int failed{};
    int skipped{};
};

enum class TResult : std::uint8_t {
    Skipped,
    Failed,
    Passed
};
enum class TAssertType : std::uint8_t {
    More,
    MoreEqual,
    Less,
    LessEqual,
    Equal
};

struct TestResult {
    std::string result_description{};
    TResult result{TResult::Skipped};
};

struct TestCase {
    std::string group{};
    std::string name{};
    std::function<TestResult()> func;
};

class Tests {
private:
    inline bool assert_boolean(bool condition_wanted, bool condition) {
        return condition_wanted == condition;
    }

    template <typename T>
    requires (std::integral<T> && !std::same_as<T, bool>) || std::floating_point<T>
    inline static TestResult assert_value(T chosen_val, T target_val, TAssertType assert_type = TAssertType::Equal) {
        bool passed = false;
        std::string result;

        switch (assert_type) {
            default: [[fallthrough]];
            case TAssertType::Equal: {
                passed = chosen_val == target_val;
                result = passed ? "chosen and target values match!" : "chosen and target values dont match!";
            }
                break;
            case TAssertType::Less: {
                passed = chosen_val < target_val;
                result = passed ? "chosen value is less than target!" : "chosen value is not less than target!";
            }
                break;
            case TAssertType::More: {
                passed = chosen_val > target_val;
                result = passed ? "chosen value is more than target!" : "chosen value is not more than target!";
            }
                break;
            case TAssertType::LessEqual: {
                passed = chosen_val <= target_val;
                result = passed ? "chosen value is less than or equal to target!" : "chosen value is greater than target!";
            }
                break;
            case TAssertType::MoreEqual: {
                passed = chosen_val >= target_val;
                result = passed ? "chosen value is more than or equal to target!" : "chosen value is less than target!";
            }
                break;
        }

        result.append(std::format(" Chosen ({:.1f}), Target ({:.1f}) ", chosen_val, target_val));
        return { result, passed ? TResult::Passed : TResult::Failed };
    }
    inline static TestResult checkEntityHealth() {
        return {.result_description = "Entity had the correct amount of health", .result = TResult::Passed};
    }
    inline static TestResult checkEntityDurability() {
        Base::Stat durability{.origin = 500.0, .maximum = 500.0};
        Character character;
        character.stats.durability = durability;
        return assert_value(character.stats.durability.current, 500.0, TAssertType::Equal);
    }
    inline static std::vector<TestCase> test_cases{
        { .group = "Character", .name = "checkEntityHP", .func = checkEntityHealth },
        { .group = "Character", .name = "checkEntityDR", .func = checkEntityDurability }
    };
    inline static void queueResults(std::string_view current_case, const TestResult& tr) {
        switch (tr.result){
            case TResult::Passed:
                Queue::Add(std::format("{0}{1} has passed! {2}{3}", Colour::Basic::f_Green, current_case, tr.result_description, Colour::Clear));
                break;
            case TResult::Failed:
                Queue::Add(std::format("{0}{1} has failed! {2}{3}", Colour::Basic::f_Red, current_case, tr.result_description, Colour::Clear));
                break;
            case TResult::Skipped:
                Queue::Add(std::format("{0}{1} has been skipped!{2}", Colour::Basic::f_Gray, current_case, Colour::Clear));
                break;
        }
    }
    inline static void SetTotalResults(TotalTestResult& ttr, TResult result) {
        switch(result) {
            case TResult::Passed:
                ttr.passed++;
                break;
            case TResult::Failed:
                ttr.failed++;
                break;
            case TResult::Skipped:
                ttr.skipped++;
                break;
            default:
                break;
        }
    }
public:
    inline static void callWantedTests(int argc, char* argv[]) {
        const size_t count = test_cases.size();
        std::vector<uint8_t> selected(count, 0);

        if (argc >= 2) {
            for (int i = 1; i < argc; ++i) {
                const std::string_view target{argv[i]};
                bool matched = false;

                for (size_t idx = 0; idx < count; ++idx) {
                    const auto& test = test_cases[idx];
                    if (test.group == target || test.name == target) {
                        selected[idx] = 1;
                        matched = true;
                    }
                }

                if (!matched) {
                    Queue::Add(std::format("Couldn't find test cases or groups named {}", target));
                }
            }
        } else {
            std::ranges::fill(selected, uint8_t{1});
        }

        TotalTestResult ttr{};
        for (size_t idx = 0; idx < count; ++idx) {
            const auto& test = test_cases[idx];
            TestResult result = selected[idx] ? test.func() : TestResult{.result = TResult::Skipped};
            queueResults(test.name, result);
            SetTotalResults(ttr, result.result);
        }

        Log::Line("{0} Passed Tests | {1} Failed Tests | {2} Skipped Tests", ttr.passed, ttr.failed, ttr.skipped);
        Queue::Flush();
    }
};