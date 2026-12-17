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
        return {.result = TResult::Passed};
    }
public:
    inline static std::vector<TestCase> test_cases{
        { .group = "Character", .name = "checkEntityHP", .func = checkEntityHealth }
    };
    inline void printResults(std::string_view current_case, const TestResult& tr) {
        if (tr.result == TResult::Passed) {
            Log::Line("{0}{1} has passed: {2}{3}", Colour::Basic::f_BrightGreen, current_case, tr.result_description, Colour::Clear);
        }else {
            Log::Line("{0}{1} has failed: {2}{3}", Colour::Basic::f_Red, current_case, tr.result_description, Colour::Clear);
        }
    }
    inline void SetTotalResults(TotalTestResult& ttr, TResult result) {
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
    inline TotalTestResult identifyWantedTests(int argc, char* argv[]) {
        TotalTestResult ttr;
        if (argc >= 2) {
            for (int i = 1; i < argc; ++i) {
                const std::string_view target{argv[i]};
                TestResult results{};
                for (const auto& test : test_cases) {
                    if (test.group == target || test.name == target) {
                        results = test.func();
                        printResults(test.name, results);
                    }
                    SetTotalResults(ttr, results.result);
                }
            }
        }else {
            for (const auto& test : test_cases) {
                const auto& results = test.func();
                SetTotalResults(ttr, results.result);
                printResults(test.name, results);
            }
        }
        return ttr;
    }
};