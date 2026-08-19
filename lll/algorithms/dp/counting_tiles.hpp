#include <bitset>
#include <cstdint>
constexpr int64_t MOD = 1'000'000'007;

// template <typename T>
auto couting_tiles(int32_t n, int32_t m) -> int32_t
{
  constexpr int dp_size = 1001;
  constexpr int mask_size = 10;
  // std::bitset<mask_size> mask = 0b0;
  int64_t dp[dp_size][(1 << mask_size)]{};
  dp[0][0] = 1;


  // for each line...
  for (int i = 0; i < n; i++)
  {
    // iterate thought all masks
    for (uint16_t v = 0; v < (1 << m); v++)
    {
      if (!dp[i][v]) // this mask has nothing for us
        continue;

      std::bitset<mask_size> mask(v);

      // generate all new_masks
      for (uint16_t vv = 0; vv < (1 << m); vv++)
      {
        std::bitset<mask_size> new_mask(vv);

        if ((mask & new_mask).any())
          continue;

        std::bitset<mask_size> tmp(new_mask | mask);
        bool useless = 0;
        for (int j = 0; j < m; j++)
        {
          if (!tmp[j])
          {
            if ((j + 1 == m || tmp[j + 1]))
            {
              useless = 1;
              break;
            }
            j++;

          }
        }
        if (useless)
          continue;

        dp[i + 1][new_mask.to_ulong()] =
            (dp[i + 1][new_mask.to_ulong()] + dp[i][mask.to_ulong()]) % MOD;
      }
    }
  }

  return dp[n][0];
}
