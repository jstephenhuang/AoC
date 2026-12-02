#include <iostream>
#include <queue>
#include <string>
#include <map>

using Container = std::pair<int, int>; // count, id

int part1(const std::vector<std::string>& ids) {
    std::map<int, int> containers;

    for (const std::string& id : ids) {
       containers[std::stoi(id)] ++; 
    }
    
    std::priority_queue<Container> pq; 

    for (const auto&[id, n] : containers) {
        pq.push({n, id});
    }

    int ans = pq.top().second;
    pq.pop();
    
    ans *= pq.top().second;
    pq.pop();
    
    ans *= pq.top().second;
    pq.pop();

    return ans;
}

int part2(const std::vector<std::string>& ids) {
    std::map<int, int> containers;

    for (const std::string& id : ids) {
       containers[std::stoi(id)] ++; 
    }
    
    std::priority_queue<Container, std::vector<Container>, std::greater<Container>> pq; 

    for (const auto&[id, n] : containers) {
        pq.push({n, id});
    }

    int ans = pq.top().second;
    pq.pop();
    
    ans *= pq.top().second;
    pq.pop();
    
    ans *= pq.top().second;
    pq.pop();

    return ans;
}

int main() {
    std::vector<std::string> ids;
    std::string line;

    while(std::getline(std::cin, line)) {
        ids.push_back(line);
    }
    // got correct answer: 122120325 
    // stopwatch: 00:39:00
    std::cout << "part 1: " << part1(ids) << "\n";

    // got correct answer: 134809948
    // stopwatch: 00:48:00
    std::cout << "part 2: " << part2(ids) << "\n";
    
    return 0;
}

/* Reflection 
 * 
 * Part 1
 *
 * I don't know why I still have this feeling of trying to be perfect man seeing on how I can just use an array or just a map.
 * That is a really bad mentality. I should just do something that will work even if the implementation is horrible and ugly looking.
 * And see how I can improve it afterwards.
 * For some reason I thought using a map and a priority queue was too much.
 * Anyways...
 *
 * I just store the container id and incrementing its count when we encounter its id in our list of ids.
 * Then for each of the ids, I push the count in a priority queue which is a max heap by default.
 * Then pop the top three containers which are the three most common containers.
 * Then multiply all ids which gives us our answer.
 *
 * Part 2
 *
 * Changed the max heap from part 1 to a min heap. Everything else stayed the same.
 *
 * Takeaways
 *
 * Not sure if I will ever memorize the syntax for getting lines from the input user.
 * Just write a working solution and optimize later.
 * 
 * */

