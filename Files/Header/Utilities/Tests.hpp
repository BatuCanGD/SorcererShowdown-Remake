#include "../Logger/Logger.hpp"
#include "../Components/Colours.hpp"
#include <string>
#include <cstdint>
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

struct TestResult {
    std::string result_description;
    TResult result{TResult::Skipped};
};

struct TestCase {
    std::string group;
    std::string name;
    std::function<TestResult()> func;
};

class Tests {
private:
    inline static TestResult checkEntityHealth() {
        return {.result_description = "Entity had the correct amount of health", .result = TResult::Passed};
    }
    inline static TestResult checkEntityDurability() {
        return {.result_description = "Entity durability did not return to normal", .result = TResult::Failed};
    }
public:
    inline static std::vector<TestCase> test_cases{
        { .group = "Character", .name = "checkEntityHP", .func = checkEntityHealth },
        { .group = "Character", .name = "checkEntityDR", .func = checkEntityDurability }
    };
    static inline void printResults(std::string_view current_case, const TestResult& tr) {
        switch (tr.result){
            case TResult::Passed:
                Log::Line("{0}{1} has passed! {2}{3}", Colour::Basic::f_Green, current_case, tr.result_description, Colour::Clear);
                break;
            case TResult::Failed:
                Log::Line("{0}{1} has failed! {2}{3}", Colour::Basic::f_Red, current_case, tr.result_description, Colour::Clear);
                break;
            case TResult::Skipped:
                Log::Line("{0}{1} has been skipped!{2}", Colour::Basic::f_Gray, current_case, Colour::Clear);
                break;
        }
    }
    static inline void SetTotalResults(TotalTestResult& ttr, TResult result) {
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
    static inline void callWantedTests(int argc, char* argv[]) {
        TotalTestResult ttr;
        std::vector<std::string> asked_cases;
        if (argc >= 2) {
            for (int i = 1; i < argc; ++i) {
                const std::string_view target{argv[i]};
                for (const auto& test : test_cases) {
                    TestResult results{.result = TResult::Skipped};
                    if (test.group == target || test.name == target) {
                        results = test.func();
                    }
                    printResults(test.name, results);
                    SetTotalResults(ttr, results.result);
                }
                if (ttr.passed == 0 && ttr.failed == 0){
                    asked_cases.emplace_back(std::string{argv[i]});
                }
            }
        }else {
            for (const auto& test : test_cases) {
                const auto& results = test.func();
                SetTotalResults(ttr, results.result);
                printResults(test.name, results);
            }
        }
        Log::Line("{0} Passed Tests | {1} Failed Tests | {2} Skipped Tests", ttr.passed, ttr.failed, ttr.skipped);
        for (const auto& c:asked_cases){
            Log::Error("Couldn't find the Test Case/Group called {}", c);
        }
    }
};