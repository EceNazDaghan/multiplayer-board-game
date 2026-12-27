#include "Benchmark.h"
#include "GameManager.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <stdexcept>

void runBenchmark(const std::string& csvPath, std::ostream& out) {
    using Clock = std::chrono::steady_clock;
    constexpr int trials = 7;
    std::ofstream csv(csvPath);
    if (!csv) throw std::runtime_error("Cannot open benchmark CSV: " + csvPath);
    csv << "PlayerCount,TrialCount,BuildTimeMs,SimulationTimeMs,TotalTimeMs,PointerAdvances,EliminationCount\n";
    csv << std::fixed << std::setprecision(6);
    out << "Benchmark: 7 trials; independent medians; seed 2233; milliseconds\n";
    for (int n : {10, 100, 1000, 10000, 100000}) {
        std::array<double, trials> build{}, simulation{}, total{};
        std::uint64_t advances = 0;
        std::size_t eliminated = 0;
        for (int t = 0; t < trials; ++t) {
            GameManager game(2233);
            const auto begin = Clock::now();
            for (int i = 0; i < n; ++i) game.addPlayer("Player");
            const auto built = Clock::now();
            game.runAutomatic(); // Includes RNG, preview, history allocation, deletion.
            const auto done = Clock::now();
            build[t] = std::chrono::duration<double, std::milli>(built - begin).count();
            simulation[t] = std::chrono::duration<double, std::milli>(done - built).count();
            total[t] = std::chrono::duration<double, std::milli>(done - begin).count();
            advances = game.advances();
            eliminated = game.eliminations().size();
            if (eliminated != static_cast<std::size_t>(n - 1) || !game.active().validate())
                throw std::runtime_error("Benchmark correctness check failed.");
        } // Destruction and validation are outside measured time.
        std::sort(build.begin(), build.end());
        std::sort(simulation.begin(), simulation.end());
        std::sort(total.begin(), total.end());
        csv << n << ',' << trials << ',' << build[3] << ',' << simulation[3] << ',' << total[3]
            << ',' << advances << ',' << eliminated << '\n';
        out << n << " players: build=" << build[3] << " core=" << simulation[3]
            << " total=" << total[3] << " advances=" << advances << " eliminations=" << eliminated << '\n';
    }
    if (!csv) throw std::runtime_error("Failed writing benchmark CSV.");
    out << "CSV saved to " << csvPath << '\n';
}
