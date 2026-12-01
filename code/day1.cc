#include <bits/stdc++.h>

using namespace std;

int
main ()
{
  using ui = unsigned int;
  ifstream input ("../input/day1.txt");
  array<ui, 1000uz> bucket {};
  pair<ui, ui> topOne { 0u, 0u }, topTwo { 0u, 0u }, topThree { 0u, 0u };

  for (ui num; input >> num;)
  {
    ++bucket[num];

    if (bucket[num] > topOne.second)
    {
      swap (topThree, topTwo);
      swap (topTwo, topOne);
      topOne.first = num;
      topOne.second = bucket[num];
    }
    else if (bucket[num] > topTwo.second)
    {
      swap (topThree, topTwo);
      topTwo.first = num;
      topTwo.second = bucket[num];
    }
    else if (bucket[num] > topThree.second)
    {
      topThree.first = num;
      topThree.second = bucket[num];
    }
  }

  std::println ("Phase 1: {}", topOne.first * topTwo.first * topThree.first);

  topOne = { 0u, 1000u };
  topTwo = { 0u, 1000u };
  topThree = { 0u, 1000u };

  for (size_t i {}; i < bucket.size (); ++i)
  {
    if (bucket[i] == 0u)
      continue;

    if (bucket[i] < topOne.second)
    {
      swap (topThree, topTwo);
      swap (topTwo, topOne);
      topOne.first = i;
      topOne.second = bucket[i];
    }
    else if (bucket[i] < topTwo.second)
    {
      swap (topThree, topTwo);
      topTwo.first = i;
      topTwo.second = bucket[i];
    }
    else if (bucket[i] < topThree.second)
    {
      topThree.first = i;
      topThree.second = bucket[i];
    }
  }

  std::println ("Phase 2: {}", topOne.first * topTwo.first * topThree.first);
}
