#include <cstddef>
#include <ranges>


template <size_t MaxCapacity = 100'005, std::ranges::input_range R>
auto knapsack_01(const R &items, int64_t capacity) -> int64_t
{
  int64_t dp[MaxCapacity + 1]{};

  for (auto &[weight, value] : items)
  {
    for (int64_t i = capacity; i >= weight; i--)
    {
      dp[i] = std::max(dp[i], dp[i - weight] + value);
    }
  }

  return dp[capacity];
}
