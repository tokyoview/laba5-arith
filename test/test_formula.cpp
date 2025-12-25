#include <gtest.h>
#include "TFormula.h"
#include "TFormula.cpp"

TEST(FormulaTest, CheckBracketsCorrect)
{
  TFormula f("(1+2)*(3-4)");
  EXPECT_EQ(f.FormulaChecker(), 0);
}

TEST(FormulaTest, CheckBracketsIncorrect)
{
  TFormula f("((1+2)*(3-4)");
  EXPECT_GT(f.FormulaChecker(), 0);
}

TEST(FormulaTest, SimpleConversion)
{
  TFormula f("1+2");
  f.FormulaConverter();
  EXPECT_STREQ(f.GetPostfix(), "1 2 + ");
}

TEST(FormulaTest, ComplexConversion)
{
  TFormula f("1+2*(3-2)-4");
  f.FormulaConverter();
  EXPECT_STREQ(f.GetPostfix(), "1 2 3 2 - * + 4 - ");
}

TEST(FormulaTest, SimpleCalculation)
{
  TFormula f("1+2");
  f.FormulaConverter();
  EXPECT_DOUBLE_EQ(f.FormulaCalculator(), 3.0);
}

TEST(FormulaTest, ComplexCalculation)
{
  TFormula f("1+2*(3-2)-4");
  f.FormulaConverter();
  EXPECT_DOUBLE_EQ(f.FormulaCalculator(), -1.0);
}

TEST(FormulaTest, DivisionByZero)
{
  TFormula f("1/0");
  f.FormulaConverter();
  EXPECT_THROW(f.FormulaCalculator(), const char*);
}

TEST(FormulaTest, InvalidExpression)
{
  TFormula f("1++1");
  f.FormulaConverter();
  EXPECT_THROW(f.FormulaCalculator(), const char*);
}

TEST(FormulaTest, EmptyExpression)
{
  TFormula f("");
  EXPECT_EQ(f.FormulaChecker(), 0);
  f.FormulaConverter();
  EXPECT_STREQ(f.GetPostfix(), "");
}

TEST(FormulaTest, DecimalNumbers)
{
  TFormula f("1.5+2.5");
  f.FormulaConverter();
  EXPECT_DOUBLE_EQ(f.FormulaCalculator(), 4.0);
}