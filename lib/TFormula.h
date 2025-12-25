#pragma once
#include <iostream>
#include <cstring>
#include <cctype>
#include <cmath>
#include "TStack.h"

const int MaxLength = 255;

class TFormula
{
private:
  char Formula[MaxLength];
  char PostfixForm[MaxLength];
  int CheckBrackets();
  int Priority(char op);
public:
  TFormula(const char *form = "");
  const char* GetInfix() { return Formula; }
  const char* GetPostfix() { return PostfixForm; }
  int FormulaChecker();
  int FormulaConverter();
  double FormulaCalculator();
};