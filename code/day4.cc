#include <bits/stdc++.h>

using namespace std;

bool
test (const string_view line, const string_view instr)
{
  for (int i {}; i < line.length (); i += instr.length ())
  {
    for (int j {}; i + j < line.length () and j < instr.length (); ++j)
      if (line[i + j] not_eq '?' and line[i + j] not_eq instr[j])
        return false;
  }
  return true;
}

bool
testChar (const string_view line, char c, int idx, int len)
{
  for (int i { idx }; i < line.length (); i += len)
    if (line[i] not_eq '?' and line[i] not_eq c)
      return false;
  return true;
}

bool
bruteForce (const string_view line, string& instr, int idx = 0)
{
  static const string_view COLORS { "roygbv" };

  if (idx == instr.length ())
    return test (line, instr);

  idx = instr.find ('?', idx);

  if (idx not_eq -1)
  {
    char& last { instr[idx] };
    for (const char candidate : COLORS)
    {
      if (not testChar (line, candidate, idx, instr.length ()))
        continue;

      last = candidate;
      if (bruteForce (line, instr, idx + 1))
        return true;
    }
    last = '?';
  }
  else
    return test (line, instr);

  return false;
}

int
getInstructions (const string_view line)
{
  int instructions {};
  string program;

  for (const char c : line)
  {
    ++instructions;
    program += c;

    if (bruteForce (line, program))
      break;
  }

  return instructions;
}

int
main ()
{
  ifstream input ("../input/day4.txt");
  int instructions {};
  string giantBarCode;

  for (string line; input >> line; instructions += getInstructions (line))
    giantBarCode += line;

  println ("Phase 1: {}", instructions);

  println ("Phase 2: {}", getInstructions (giantBarCode));
}
