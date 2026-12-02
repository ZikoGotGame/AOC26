#include <bits/stdc++.h>

using namespace std;

static const string_view COLORS { "roygbv" };

int
getDistance (const string_view program)
{
  int distanceTravelled {}, pos {};

  for (const auto c : program)
  {
    int newPos { static_cast<int> (COLORS.find (c)) };

    if (newPos == pos)
      distanceTravelled += 6;
    else
      distanceTravelled += pos > newPos ? 6 - pos + newPos : newPos - pos;

    pos = newPos;
  }
  return distanceTravelled;
}

int
main ()
{
  ifstream input ("../input/day2.txt");
  string program;
  input >> program;
  int distanceTravelled { getDistance (program) };

  println ("Phase 1: {}", distanceTravelled);

  ranges::sort (program,
                [&] (const auto& a, const auto& b)
                { return COLORS.find (a) < COLORS.find (b); });
  size_t startReverse { program.find_last_of ('r') + 1 };
  reverse (program.begin () + startReverse, program.end ());

  distanceTravelled = getDistance (program);

  println ("Phase 2: {}", distanceTravelled);
}
