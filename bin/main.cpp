#include <iostream>
#include "TFormula.h"

int main()
{
  setlocale(LC_ALL, "Russian");

  {
    TFormula f("1+2");
    std::cout << "Тест 1: 1+2" << std::endl;
    int errors = f.FormulaChecker();
    if (errors == 0)
      {
        f.FormulaConverter();
        std::cout << "Постфиксная форма: " << f.GetPostfix() << std::endl;
        double res = f.FormulaCalculator();
        std::cout << "Результат: " << res << std::endl;
      }
    std::cout << std::endl;
  }

  {
    TFormula f("1+2*(3-2)-4");
    std::cout << "Тест 2: 1+2*(3-2)-4" << std::endl;
    int errors = f.FormulaChecker();
    if (errors == 0)
      {
        f.FormulaConverter();
        std::cout << "Постфиксная форма: " << f.GetPostfix() << std::endl;
        double res = f.FormulaCalculator();
        std::cout << "Результат: " << res << std::endl;
      }
    std::cout << std::endl;
  }

  {
    TFormula f("((((1+23)*1-22)+5)*2-(7");
    std::cout << "Тест 3: ((((1+23)*1-22)+5)*2-(7" << std::endl;
    int errors = f.FormulaChecker();
    if (errors == 0)
      {
        f.FormulaConverter();
        std::cout << "Постфиксная форма: " << f.GetPostfix() << std::endl;
        double res = f.FormulaCalculator();
        std::cout << "Результат: " << res << std::endl;
      }
    else
      {
        std::cout << "Перевод и вычисление невозможны из-за ошибок в скобках." << std::endl;
      }
    std::cout << std::endl;
  }

  {
    TFormula f("1+2/(3-3)");
    std::cout << "Тест 4: 1+2/(3-3)" << std::endl;
    int errors = f.FormulaChecker();
    if (errors == 0)
      {
        f.FormulaConverter();
        std::cout << "Постфиксная форма: " << f.GetPostfix() << std::endl;
        try
          {
            double res = f.FormulaCalculator();
            std::cout << "Результат: " << res << std::endl;
          }
        catch (const char* msg)
          {
            std::cout << "Ошибка: " << msg << std::endl;
          }
      }
    std::cout << std::endl;
  }

  {
    TFormula f("1++1");
    std::cout << "Тест 5: 1++1" << std::endl;
    int errors = f.FormulaChecker();
    if (errors == 0)
      {
        f.FormulaConverter();
        std::cout << "Постфиксная форма: " << f.GetPostfix() << std::endl;
        try
          {
            double res = f.FormulaCalculator();
            std::cout << "Результат: " << res << std::endl;
          }
        catch (const char* msg)
          {
            std::cout << "Ошибка: " << msg << std::endl;
          }
      }
    std::cout << std::endl;
  }

  return 0;
}