#include <cstdint>
#include <deque>
#include <iostream>
#include <vector>

struct ItemGroup {
    int weight;
    std::int64_t value;
    int count;
};

struct Candidate {
    int step;
    std::int64_t score;
};

void AddGroup(const ItemGroup& group, int capacity, std::vector<std::int64_t>& best) {
    if (group.weight > capacity) {
        return;
    }

    std::deque<Candidate> candidates;
    for (int residue = 0; residue < group.weight; ++residue) {
        candidates.clear();
        int step = 0;
        for (int weight = residue; weight <= capacity; weight += group.weight, ++step) {
            if (!candidates.empty() && candidates.front().step < step - group.count) {
                candidates.pop_front();
            }

            // Save the previous group's value before overwriting this capacity.
            // A predecessor at step j contributes best[j] - j * value to the maximum.
            const std::int64_t offset = step * group.value;
            const std::int64_t score = best[weight] - offset;
            while (!candidates.empty() && candidates.back().score <= score) {
                candidates.pop_back();
            }
            candidates.push_back({step, score});
            best[weight] = candidates.front().score + offset;
        }
    }
}

int main() {
    int group_count;
    int capacity;
    std::cin >> group_count >> capacity;

    std::vector<std::int64_t> best(capacity + 1, 0);
    for (int index = 0; index < group_count; ++index) {
        ItemGroup group;
        std::cin >> group.weight >> group.value >> group.count;
        AddGroup(group, capacity, best);
    }
    std::cout << best.back() << '\n';
    return 0;
}
