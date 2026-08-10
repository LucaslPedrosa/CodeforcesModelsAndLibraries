
#include <array>
#include <cstdint>
#include <mdspan>

template <uint32_t MOD = 1'000'000'007, uint32_t SIZE = 1001>
auto count_grid_paths(std::mdspan<bool, std::dims<2>> grid) -> uint32_t
{
  const uint64_t rows = grid.extent(0);
  const uint64_t cols = grid.extent(1);
  auto size = rows * cols;

  std::array<uint32_t, SIZE> dp;
  // grid[x][y] == 1 means its unacessable

  if (grid[size - 1, size - 1])
    return 0;

  dp[size - 1] = 1;

  for (auto i{size - 1}; i < size; i--)
  {
    for (auto j{size - 1}; j < size; j--)
    {
      if (grid[i, j])
      {
        dp[j] = 0;
        continue;
      }

      dp[j] += dp[j + 1];
      if (dp[j] >= MOD)
        dp[j] -= MOD;
    }
  }


  return dp[0];
}
