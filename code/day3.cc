#include <bits/stdc++.h>
#include <cassert>

using namespace std;

int
main ()
{
  ifstream input ("../input/day3.txt");
  vector<string> grid;
  string line;
  unsigned int squares {};

  while (getline (input, line))
    grid.push_back (line);

  for (int i {}; i < grid.size (); ++i)
  {
    string_view line { grid[i] };
    for (int j {}; j < line.length (); ++j)
    {
      if (line[j] not_eq '#')
        continue;

      for (int k { j + 1 }; k < line.length (); ++k)
      {
        if (line[k] not_eq '#')
          continue;

        int sideLength { k - j };

        if (i + sideLength < grid.size () and grid[i + sideLength][j] == '#' and
            grid[i + sideLength][k] == '#')
          ++squares;
      }
    }
  }

  println ("Phase 1: {}", squares);

  for (int i {}; i < grid.size (); ++i)
  {
    for (int j {}; j < grid[i].length (); ++j)
    {
      if (grid[i][j] not_eq '#')
        continue;

      for (int k { i + 1 }; k < grid.size (); ++k)
      {
        for (int l { j + 1 }; l < grid[k].length (); ++l)
        {
          if (grid[k][l] not_eq '#')
            continue;

          int over { l - j }, under { k - i };
          int p2i { i + over }, p2j { j - under };

          if (p2i < grid.size () and p2j >= 0 and grid[p2i][p2j] == '#')
          {
            int p3i { p2i + under }, p3j { p2j + over };
            if (p3i < grid.size () and p3j < grid[i].length () and
                grid[p3i][p3j] == '#')
              ++squares;
          }
        }
      }
    }
  }

  println ("Phase 2: {}", squares);
}
