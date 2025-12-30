#include "Leaderboard.hpp"
#include "Player.hpp"
#include "PlayerStream.hpp"
#include <vector>
#include <iostream>
#include <iomanip>
#include <unordered_map>

//write test case for quickselect and rankIncoming() 
//choosing a pivot for quicksort by median3 c++

// Helper function to print players
void printPlayers(const std::string& message, const std::vector<Player>& players) {
    std::cout << message << "\n";
    for (const auto& player : players) {
        std::cout << player.name_ << " (Level: " << player.level_ << ")\n";
    }
    std::cout << "------------------------\n";
}

// Helper function to print cutoffs for rankIncoming
void printCutoffs(const std::unordered_map<size_t, size_t>& cutoffs) {
    std::cout << "Cutoffs:\n";
    for (const auto& entry : cutoffs) {
        std::cout << "After " << entry.first << " players: Minimum level " << entry.second << "\n";
    }
    std::cout << "------------------------\n";
}

// Helper function to print quickSelectRank results
void printQuickSelectResult(const std::string& testName, const std::vector<Player>& players, const RankingResult& result) {
    std::cout << "\n=== " << testName << " ===\n";
    printPlayers("Input:", players);
    printPlayers("Top 10% (sorted):", result.top_);
    std::cout << "Elapsed time: " << result.elapsed_ << " ms\n";
    std::cout << "----------------------------------------\n";
}

int main() {
    // std::cout << "\n=== Testing HeapRank Function ===\n\n";

    // // Test Case 1: Normal case with 10 players
    // {
    //     std::vector<Player> players = {
    //         Player("Alice", 150),
    //         Player("Bob", 300),
    //         Player("Charlie", 200),
    //         Player("David", 400),
    //         Player("Eve", 250),
    //         Player("Frank", 175),
    //         Player("Grace", 325),
    //         Player("Henry", 225),
    //         Player("Ivy", 375),
    //         Player("Jack", 275)
    //     };

    //     std::cout << "Test Case 1: 10 players (should select top 1 player)\n";
    //     printPlayers("Before heapRank:", players);
        
    //     RankingResult result = Offline::heapRank(players);
        
    //     printPlayers("Result (top 10%):", result.top_);
    //     std::cout << "Time taken: " << result.elapsed_ << " ms\n\n";
    // }

    // // Test Case 2: Exactly 20 players for clear 10% calculation
    // {
    //     std::vector<Player> players;
    //     for (int i = 1; i <= 20; ++i) {
    //         players.push_back(Player("Player" + std::to_string(i), i * 50));
    //     }

    //     std::cout << "Test Case 2: 20 players (should select top 2 players)\n";
    //     printPlayers("Before heapRank:", players);
        
    //     RankingResult result = Offline::heapRank(players);
        
    //     printPlayers("Result (top 10%):", result.top_);
    //     std::cout << "Time taken: " << result.elapsed_ << " ms\n\n";
    // }

    // // Test Case 3: Edge case - Empty vector
    // {
    //     std::vector<Player> players;
    //     std::cout << "Test Case 3: Empty vector\n";
    //     RankingResult result = Offline::heapRank(players);
    //     printPlayers("Result:", result.top_);
    //     std::cout << "Time taken: " << result.elapsed_ << " ms\n\n";
    // }

    // // Test Case 4: Edge case - Single player
    // {
    //     std::vector<Player> players = {Player("Solo", 100)};
    //     std::cout << "Test Case 4: Single player\n";
    //     printPlayers("Before heapRank:", players);
        
    //     RankingResult result = Offline::heapRank(players);
        
    //     printPlayers("Result:", result.top_);
    //     std::cout << "Time taken: " << result.elapsed_ << " ms\n\n";
    // }

    // // Test Case 5: All players with same score
    // {
    //     std::vector<Player> players = {
    //         Player("Same1", 100),
    //         Player("Same2", 100),
    //         Player("Same3", 100),
    //         Player("Same4", 100),
    //         Player("Same5", 100)
    //     };

    //     std::cout << "Test Case 5: All players with same score\n";
    //     printPlayers("Before heapRank:", players);
        
    //     RankingResult result = Offline::heapRank(players);
        
    //     printPlayers("Result:", result.top_);
    //     std::cout << "Time taken: " << result.elapsed_ << " ms\n\n";
    // }

    // // ---------- quickSelectRank Tests ----------
    std::cout << "\n=== Testing quickSelectRank Function ===\n\n";

    // Test 1: Normal case
    {
        std::vector<Player> players = {
            Player("Alice", 150),
            Player("Bob", 300),
            Player("Charlie", 200),
            Player("David", 400),
            Player("Eve", 250),
            Player("Frank", 175),
            Player("Grace", 325),
            Player("Henry", 225),
            Player("Ivy", 375),
            Player("Jack", 275)
        };
        std::cout << "Test 1: 10 players\n";
        printPlayers("Before quickSelectRank:", players);
        RankingResult result = Offline::quickSelectRank(players);
        printPlayers("Result (top 10%):", result.top_);
        std::cout << "Time taken: " << result.elapsed_ << " ms\n\n";
    }

    // Test 2: Empty vector
    {
        std::vector<Player> players;
        std::cout << "Test 2: Empty vector\n";
        RankingResult result = Offline::quickSelectRank(players);
        printPlayers("Result:", result.top_);
        std::cout << "Time taken: " << result.elapsed_ << " ms\n\n";
    }

    // Test 3: Single player
    {
        std::vector<Player> players = {Player("Solo", 100)};
        std::cout << "Test 3: Single player\n";
        printPlayers("Before quickSelectRank:", players);
        RankingResult result = Offline::quickSelectRank(players);
        printPlayers("Result:", result.top_);
        std::cout << "Time taken: " << result.elapsed_ << " ms\n\n";
    }

    // Test 4: All players with same score
    {
        std::vector<Player> players = {
            Player("Same1", 100),
            Player("Same2", 100),
            Player("Same3", 100),
            Player("Same4", 100),
            Player("Same5", 100)
        };
        std::cout << "Test 4: All players with same score\n";
        printPlayers("Before quickSelectRank:", players);
        RankingResult result = Offline::quickSelectRank(players);
        printPlayers("Result:", result.top_);
        std::cout << "Time taken: " << result.elapsed_ << " ms\n\n";
    }

    // Test 5: Larger dataset (20 players)
    {
        std::vector<Player> players;
        for (int i = 1; i <= 17; ++i) {
            players.push_back(Player("Player" + std::to_string(i), i * 50));
        }
        RankingResult result = Offline::quickSelectRank(players);
        printQuickSelectResult("Test 5: 20 players", players, result);
    }

    // ---------- rankIncoming Tests ----------
    // std::cout << "\n=== Testing rankIncoming Function ===\n\n";

    //Test 1: Normal case
    // {
    //     std::vector<Player> players = {
    //         Player("Alice", 150),
    //         Player("Bob", 300),
    //         Player("Charlie", 200),
    //         Player("David", 400),
    //         Player("Eve", 250),
    //         Player("Frank", 175),
    //         Player("Grace", 325),
    //         Player("Henry", 225),
    //         Player("Ivy", 375),
    //         Player("Jack", 275)
    //     };
    //     VectorPlayerStream stream(players);
    //     std::cout << "Test 1: 10 players, reporting interval 3\n";
    //     RankingResult result = Online::rankIncoming(stream, 3);
    //     printPlayers("Result (top N):", result.top_);
    //     printCutoffs(result.cutoffs_);
    //     std::cout << "Time taken: " << result.elapsed_ << " ms\n\n";
    // }

    // //Test 2: Empty vector
    // {
    //     std::vector<Player> players;
    //     VectorPlayerStream stream(players);
    //     std::cout << "Test 2: Empty vector, reporting interval 3\n";
    //     RankingResult result = Online::rankIncoming(stream, 3);
    //     printPlayers("Result:", result.top_);
    //     printCutoffs(result.cutoffs_);
    //     std::cout << "Time taken: " << result.elapsed_ << " ms\n\n";
    // }

    // // Test 3: Single player
    // {
    //     std::vector<Player> players = {Player("Solo", 100)};
    //     VectorPlayerStream stream(players);
    //     std::cout << "Test 3: Single player, reporting interval 1\n";
    //     RankingResult result = Online::rankIncoming(stream, 1);
    //     printPlayers("Result:", result.top_);
    //     printCutoffs(result.cutoffs_);
    //     std::cout << "Time taken: " << result.elapsed_ << " ms\n\n";
    // }

    // Test 4: All players with same score
    // {
    //     std::vector<Player> players = {
    //         Player("Same1", 100),
    //         Player("Same2", 100),
    //         Player("Same3", 100),
    //         Player("Same4", 100),
    //         Player("Same5", 100)
    //     };
    //     VectorPlayerStream stream(players);
    //     std::cout << "Test 4: All players with same score, reporting interval 2\n";
    //     RankingResult result = Online::rankIncoming(stream, 2);
    //     printPlayers("Result:", result.top_);
    //     printCutoffs(result.cutoffs_);
    //     std::cout << "Time taken: " << result.elapsed_ << " ms\n\n";
    // }

    return 0;
}

