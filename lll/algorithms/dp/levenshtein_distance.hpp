#include <cstddef>
#include <cstdint>
#include <functional>

struct Leven_config
{
  static constexpr int64_t cost_adding = 1;
  static constexpr int64_t cost_removing = 1;
  static constexpr int64_t cost_replacement = 1;
  static constexpr size_t dpsize = 5000;
};

template <class Config = Leven_config>
struct Reverse_leven_config : Config
{
  static constexpr int64_t cost_adding = Config::cost_removing;
  static constexpr int64_t cost_removing = Config::cost_adding;
};

template <class Config = Leven_config, std::ranges::forward_range R1, std::ranges::forward_range R2,
          class Equal = std::ranges::equal_to>
  requires std::indirect_binary_predicate<Equal, std::ranges::iterator_t<R1>,
                                          std::ranges::iterator_t<R2>>
constexpr auto levenshtein_distance(R1 &&lhs, R2 &&rhs, int64_t size_n, int64_t size_m,
                                    Equal equal = {}) -> int64_t
{
  constexpr int64_t dpsize = Config::dpsize;
  constexpr int64_t cost_adding = Config::cost_adding;
  constexpr int64_t cost_removing = Config::cost_removing;
  constexpr int64_t cost_replacement = Config::cost_replacement;

  constexpr int64_t cost_keep_size = std::min(cost_adding + cost_removing, cost_replacement);

  int64_t dp[dpsize + 1];

  size_n = std::min(size_n, dpsize);
  size_m = std::min(size_m, dpsize);


  for (auto i{0}; i <= size_m; i++)
  {
    dp[i] = i * cost_adding;
  }

  int64_t diagonal = 0;
  int64_t tmp_diago;

  auto it_lhs = std::ranges::begin(lhs);
  auto it_rhs = std::ranges::begin(rhs);

  for (auto i{1}; i <= size_n; i++)
  {
    diagonal = (i - 1) * cost_removing;
    dp[0] = i * cost_removing;

    it_rhs = std::ranges::begin(rhs);
    for (auto j{1}; j <= size_m; j++)
    {
      tmp_diago = dp[j];
      dp[j] = std::min({dp[j - 1] + cost_adding, dp[j] + cost_removing,
                        diagonal + cost_keep_size * !(equal(*it_lhs, *it_rhs))});
      diagonal = tmp_diago;
      it_rhs++;

    }
    it_lhs++;
  }

  return dp[size_m];
}

template <class Config = Leven_config, std::ranges::forward_range R1, std::ranges::forward_range R2,
          class Equal = std::ranges::equal_to>
  requires std::indirect_binary_predicate<Equal, std::ranges::iterator_t<R1>,
                                          std::ranges::iterator_t<R2>>
constexpr auto levenshtein(R1 &&lhs, R2 &&rhs, Equal equal = {}) -> int64_t
{

  size_t size_n = std::ranges::distance(lhs);
  size_t size_m = std::ranges::distance(rhs);
  if (size_n < size_m)
  {
    return levenshtein_distance<Reverse_leven_config<Config>>(rhs, lhs, size_m, size_n, equal);
  }
  else
  {
    return levenshtein_distance<Config>(lhs, rhs, size_n, size_m, equal);
  }
}
