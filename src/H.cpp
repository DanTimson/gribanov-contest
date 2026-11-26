#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <iostream>
#include <vector>

struct Diamond {
    std::int64_t weight;
    std::int64_t value;
};

struct Subset {
    std::int64_t weight;
    std::int64_t value;
    std::uint32_t mask;
};

std::vector<Subset> EnumerateSubsets(const std::vector<Diamond>& diamonds, int begin, int end) {
    std::vector<Subset> subsets = {{0, 0, 0}};
    subsets.reserve(std::size_t{1} << (end - begin));
    for (int index = begin; index < end; ++index) {
        const auto previous_size = subsets.size();
        const auto bit = std::uint32_t{1} << index;
        for (std::size_t pos = 0; pos < previous_size; ++pos) {
            const Subset& base = subsets[pos];
            subsets.push_back({base.weight + diamonds[index].weight,
                               base.value + diamonds[index].value, base.mask | bit});
        }
    }
    std::sort(subsets.begin(), subsets.end(), [](const Subset& first, const Subset& second) {
        return first.weight < second.weight;
    });
    return subsets;
}

std::uint32_t ChooseGift(const std::vector<Diamond>& diamonds, std::int64_t minimum,
                         std::int64_t maximum) {
    const int count = static_cast<int>(diamonds.size());
    const auto left = EnumerateSubsets(diamonds, 0, count / 2);
    const auto right = EnumerateSubsets(diamonds, count / 2, count);

    std::int64_t best_value = -1;
    std::uint32_t best_mask = 0;
    std::deque<std::size_t> candidates;
    std::size_t next = 0;
    // As the left weight falls, both ends of the allowed right-weight interval rise.
    for (auto subset = left.rbegin(); subset != left.rend(); ++subset) {
        while (next < right.size() && right[next].weight <= maximum - subset->weight) {
            while (!candidates.empty() && right[candidates.back()].value <= right[next].value) {
                candidates.pop_back();
            }
            candidates.push_back(next);
            ++next;
        }
        while (!candidates.empty() && right[candidates.front()].weight < minimum - subset->weight) {
            candidates.pop_front();
        }
        if (!candidates.empty()) {
            const Subset& partner = right[candidates.front()];
            const auto value = subset->value + partner.value;
            if (value > best_value) {
                best_value = value;
                best_mask = subset->mask | partner.mask;
            }
        }
    }
    return best_mask;
}

int main() {
    int count;
    std::int64_t minimum;
    std::int64_t maximum;
    std::cin >> count >> minimum >> maximum;
    std::vector<Diamond> diamonds(count);
    for (auto& diamond : diamonds) {
        std::cin >> diamond.weight >> diamond.value;
    }

    const auto mask = ChooseGift(diamonds, minimum, maximum);
    std::vector<int> indices;
    for (int index = 0; index < count; ++index) {
        if ((mask & (std::uint32_t{1} << index)) != 0) {
            indices.push_back(index + 1);
        }
    }
    std::cout << indices.size() << '\n';
    for (std::size_t pos = 0; pos < indices.size(); ++pos) {
        std::cout << indices[pos] << (pos + 1 == indices.size() ? '\n' : ' ');
    }
    return 0;
}
