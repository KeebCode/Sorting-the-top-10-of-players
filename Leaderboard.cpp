#include "Leaderboard.hpp"

/**
 * @brief Constructor for RankingResult with top players, cutoffs, and elapsed time.
 *
 * @param top Vector of top-ranked Player objects, in sorted order.
 * @param cutoffs Map of player count thresholds to minimum level cutoffs.
 *   NOTE: This is only ever non-empty for Online::rankIncoming().
 *         This parameter & the corresponding member should be empty
 *         for all Offline algorithms.
 * @param elapsed Time taken to calculate the ranking, in seconds.*/
RankingResult::RankingResult(const std::vector<Player>& top, const std::unordered_map<size_t, size_t>& cutoffs, double elapsed)
    : top_ { top }
    , cutoffs_ { cutoffs }
    , elapsed_ { elapsed }
{
}

//project 3
/**
 * @brief Uses an early-stopping version of heapsort to
 *        select and sort the top 10% of players in-place
 *        (excluding the returned RankingResult vector)
 *
 * @param players A reference to the vector of Player objects to be ranked
 * @return A Ranking Result object whose
 * - top_ vector -> Contains the top 10% of players from the input in sorted order (ascending)
 * - cutoffs_    -> Is empty
 * - elapsed_    -> Contains the duration (ms) of the selection/sorting operation
 *
 * @post The order of the parameter vector is modified.*/
RankingResult Offline::heapRank(std::vector<Player>& players){
    //base case 
    if (players.empty()) {
        return RankingResult();
    }
    //make a max-heap of the players
    std::make_heap(players.begin(), players.end());
    auto it = players.end();
    for(; it != players.end() - std::floor(0.1 * players.size()); it--){
        std::pop_heap(players.begin(), it);
    }
    //return it as RankingResult
    return RankingResult(std::vector<Player>(it, players.end()), {}, 0); 

}

/**
 * @brief Uses a mixture of quickselect/quicksort to
 *        select and sort the top 10% of players with O(log N) memory
 *        (excluding the returned RankingResult vector)
 *
 * @param players A reference to the vector of Player objects to be ranked
 * @return A Ranking Result object whose
 * - top_ vector -> Contains the top 10% of players from the input in sorted order (ascending)
 * - cutoffs_    -> Is empty
 * - elapsed_    -> Contains the duration (ms) of the selection/sorting operation
 *
 * @post The order of the parameter vector is modified.*/
RankingResult Offline::quickSelectRank(std::vector<Player>& players){
    //start timer() 
    auto start = std::chrono::high_resolution_clock::now();

    //if player is empty: stop_timer(). Return empty RankingResult with elapsed time 
    if (players.empty()) {
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::milli>(end - start).count();
        return RankingResult({}, {}, elapsed);
    }

    int top = std::floor(0.1 * players.size());

    //if top is 0: stop_timer(). Return empty RankingResult with elapsed time
    if (top == 0) {
        auto end = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::milli>(end - start).count();
        return RankingResult({}, {}, elapsed);
    }

    //find the marking the start of the top 10% of section
    int startIndex = players.size() - top;
    Offline::quickSelectRankHelper(players, 0, static_cast<int>(players.size() - 1), startIndex);
    



    //move the top 10% of players to the end of the vector. (player.size() - top , begin() + player.size() - top)
    std::vector<Player> topPlayers(players.end() - top, players.end());

    //Sort just the top 10% in place
    //std::sort(topPlayers.begin(), topPlayers.end());


    //sort it manually using quickSelectRankHelper function
    Offline::quickSelectRankHelper(players, startIndex, players.size() - 1, startIndex);

    //stop timer
    auto end = std::chrono::high_resolution_clock::now();

    //return RankingResult containing the top players and elapsed time.
    double elapsed = std::chrono::duration<double, std::milli>(end - start).count();
    return RankingResult(topPlayers, {}, elapsed);
}

//helper function
int Offline::quickSelectRankPartition(std::vector<Player>& players, int start, int end){
    //base case 
    if (players.empty()) {
        return 0;
    }
    //redo partitioning, median3
    //make a vector with the first middle and last players object
    
    //std::vector<Player> middle = {players[start],players[start + (start - end) / 2], players[end]}; //first middle object
    //std::sort(middle.begin(), middle.end());
    const Player& pivot = median3Helper(players,start,end); //middle object 

    //pivot is at this location 

    int i = start;
    int j = end - 1;
    // int mid = start + (end - start) / 2;
    // if(pivot == players[start]){
    //     std::swap(players[start], players[end]);
    // }
    // else if (pivot == players[mid]){
    //     std::swap(players[mid], players[end]);
    // }
    
    while(true){
        while(players[i] < pivot){
            i++;
        }
        while(players[j] > pivot){
            j--;
        }
        if(i < j){
            std::swap(players[i], players[j]);
        } else {
            break;
        }
    }
    std::swap(players[i], players[end]);
    return i;
}

//helper function
Player& Offline::median3Helper(std::vector<Player>& players, int start, int end){
    //example: players = {10, 80, 30, 90, 40, 50, 70, 60, 20}
    int middle = start + (end - start) / 2;
    if(players[start] > players[middle]){
        std::swap(players[start], players[middle]);
    }
    if(players[start] > players[end]){
        std::swap(players[start], players[end]);
    }
    if(players[middle] > players[end]){
        std::swap(players[middle], players[end]);
    }
    std::swap(players[middle], players[end - 1]);
    return players[end - 1];
}

/**
 * @brief A helper method that uses the quickselect algorithm
 *        to find the kth largest element in a vector of players.
 *
 * @param players A reference to the vector of Player objects to be ranked
 * @param start The starting index of the range to consider
 * @param end The ending index of the range to consider
 * @param k The index of the element to find (0-based)
 * @return A RankingResult object containing the top players and elapsed time
 */
void Offline::quickSelectRankHelper(std::vector<Player>& players, int start, int end, int k){
    //base case
    if(start >= end){
        return;
    }
    int index = quickSelectRankPartition(players, start, end);
    // if(index == k){
    //     return;
    // }
    // else if(index < k){
    //     quickSelectRankHelper(players, index + 1, end, k);
    // }
    // else{
    //     quickSelectRankHelper(players, start, index - 1, k);
    // }
    if(index > k){
        quickSelectRankHelper(players, start, index - 1, k);
    }
    quickSelectRankHelper(players, index + 1, end, k);
    
    
}

/**
 * @brief A helper method that replaces the minimum element
 * in a min-heap with a target value & preserves the heap
 * by percolating the new value down to its correct position.
 *
 * Performs in O(log N) time.
 *
 * @pre The range [first, last) is a min-heap.
 *
 * @param first An iterator to a vector of Player objects
 *      denoting the beginning of a min-heap
 *      NOTE: Unlike the textbook, this is *not* an empty slot
 *      used to store temporary values. It is the root of the heap.
 *
 * @param last An iterator to a vector of Player objects
 *      denoting one past the end of a min-heap
 *      (i.e. it is not considering a valid index of the heap)
 *
 * @param target A reference to a Player object to be inserted into the heap
 * @post
 * - The vector slice denoted from [first,last) is a min-heap
 *   into which `target` has been inserted.
 * - The contents of `target` is not guaranteed to match its original state
 *   (ie. you may move it).*/
void Online::replaceMin(PlayerIt first, PlayerIt last, Player& target){
    //checks if the heap is empty
    // if (first == last) {
    //     throw std::runtime_error("Heap is empty");
    // }
    // //replace the minimum element with the target value
    // *first = target;
    // std::make_heap(first, last, std::greater<Player>());
    // std::pop_heap(first, last, std::greater<Player>());

    // *last = target;
    // std::push_heap(first, last, std::greater<Player>());
    // std::make_heap(first, last, std::greater<Player>()); 

    
    
    
    *first = std::move(target);
    

    int start = 1;
    int heap_size = last - first;
    if(heap_size == 0){return;}
    PlayerIt temp = first;

    while(true){
        int left_child = 2 * (start);
        int right_child = left_child + 1;

        if (left_child > heap_size) break; // no children nothing else

        PlayerIt leftkid = first + (left_child - 1);
        PlayerIt smallerChild = leftkid;

        if (right_child <= heap_size) {
            PlayerIt rightkid = first + (right_child - 1);
            if(*rightkid < *smallerChild)
                smallerChild = rightkid;
        }

        // comparing the smaller child to the node we are looking at
        if (*temp < *smallerChild) break;

        // the actual swap here: with the current node with the smaller
        std::swap(*temp, *smallerChild);

        // move down the heap
        temp = smallerChild;
        start = (temp - first) + 1;
    }
}

/**
 * @brief Exhausts a stream of Players (ie. until there are none left) such that we:
 * 1) Maintain a running collection of the <reporting_interval> highest leveled players
 * 2) Record the Player level after reading every <reporting_interval> players
 *    representing the minimum level required to be in the leaderboard at that point.
 *
 * @note You should use NOT use a priority-queue.
 *       Instead, use a vector, the STL heap operations, & `replaceMin()`
 *
 * @param stream A stream providing Player objects
 * @param reporting_interval The frequency at which to record cutoff levels
 * @return A RankingResult in which:
 * - top_       -> Contains the top <reporting_interval> Players read in the stream in
 *                 sorted (least to greatest) order
 * - cutoffs_   -> Maps player count milestones to minimum level required at that point
 *                 including the minimum level after ALL players have been read, regardless
 *                 of being a multiple of the reporting interval
 * - elapsed_   -> Contains the duration (ms) of the selection/sorting operation
 *                 excluding fetching the next player in the stream
 *
 * @post All elements of the stream are read until there are none remaining.
 *
 * @example Suppose we have:
 * 1) A stream with 132 players
 * 2) A reporting interval of 50
 *
 * Then our resulting RankingResult might contain something like:
 * top_ = { Player("RECLUSE", 994), Player("WYLDER", 1002), ..., Player("DUCHESS", 1399) }, with length 50
 * cutoffs_ = { 50: 239, 100: 992, 132: 994 } (see RankingResult explanation)
 * elapsed_ = 0.003 (Your runtime will vary based on hardware)*/
RankingResult Online::rankIncoming(PlayerStream& stream, const size_t& reporting_interval){
    //base case
    if (stream.remaining() == 0) {
        return RankingResult();
    }
    
    //start
    auto start = std::chrono::high_resolution_clock::now();

    //initialize the vector of players
    std::vector<Player> players;
    std::unordered_map<size_t, size_t> cutoffs;
    size_t count = 0;
    //loop through the stream and get the players
    while (stream.remaining() > 0) {
        // if(count != 0 || count % reporting_interval == 0){
        //     cutoffs[count] = players.front().level_;
        // } //this is also a seg-fault 
        
        //ai 
        if(!players.empty() && count % reporting_interval == 0){
            cutoffs[count] = players.front().level_;
        }
        if(!players.empty()){
            cutoffs[count] = players.front().level_;
        }


        Player next_player = stream.nextPlayer();
        count++;
        if(players.size() < reporting_interval){
            players.push_back(std::move(next_player));
            std::push_heap(players.begin(), players.end(), std::greater<Player>{}); //min-heap of players 
            continue;
        }

        if(next_player < players.front()){
            continue;
        }
        //std::cout << "DEBUG: players.size() = " << players.size() << ", count = " << count << std::endl;
        replaceMin(players.begin(), players.end(), next_player); //segfault here
    }
    
    std::sort_heap(players.begin(), players.end(), std::greater<Player>{});
    std::reverse(players.begin(), players.end());
    cutoffs[count] = players.front().level_;

    //end
    auto end = std::chrono::high_resolution_clock::now();
    double elapsed = std::chrono::duration<double, std::milli>(end - start).count();
    //return the ranking result
    return RankingResult(players, cutoffs, elapsed);
}

//issue for this function: accessing something out of bounds