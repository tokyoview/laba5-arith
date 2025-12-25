#include "TFormula.h"
#include "TStack.h"
#include <iostream>

TFormula::TFormula(const char *form)
{
  if (form == nullptr)
    {
      Formula[0] = '\0';
    }
  else
    {
      strncpy(Formula, form, MaxLength - 1);
      Formula[MaxLength - 1] = '\0';
    }
  PostfixForm[0] = '\0';
}

int TFormula::CheckBrackets()
{
  TStack<int> st(100);
  int errors = 0;
  int len = strlen(Formula);
  for (int i = 0; i < len; i++)
    {
      if (Formula[i] == '(')
        {
          st.Push(i + 1);
        }
      else if (Formula[i] == ')')
        {
          if (!st.IsEmpty())
            {
              st.Pop();
            }
          else
            {
              errors++;
            }
        }
    }
  while (!st.IsEmpty())
    {
      st.Pop();
      errors++;
    }
  return errors;
}

int TFormula::Priority(char op)
{
  switch (op)
    {
    case '(': return 0;
    case '+':
    case '-': return 1;
    case '*':
    case '/': return 2;
    default: return -1;
    }
}

int TFormula::FormulaChecker()
{
  int errors = CheckBrackets();
  return errors;
}

int TFormula::FormulaConverter()
{
  if (CheckBrackets() > 0)
    {
      return 0;
    }

  TStack<char> st(100);
  int len = strlen(Formula);
  int j = 0;

  for (int i = 0; i < len; i++)
    {
      char c = Formula[i];
      if (c == ' ') continue;

      if (isdigit(c) || c == '.')
        {
          while (i < len && (isdigit(Formula[i]) || Formula[i] == '.'))
            {
              PostfixForm[j++] = Formula[i++];
            }
          PostfixForm[j++] = ' ';
          i--;
        }
      else if (c == '(')
        {
          st.Push(c);
        }
      else if (c == ')')
        {
          while (!st.IsEmpty() && st.Get() != '(')
            {
              PostfixForm[j++] = st.Get();
              PostfixForm[j++] = ' ';
              st.Pop();
            }
          if (!st.IsEmpty())
            {
              st.Pop();
            }
        }
      else if (c == '+' || c == '-' || c == '*' || c == '/')
        {
          while (!st.IsEmpty() && Priority(st.Get()) >= Priority(c))
            {
              PostfixForm[j++] = st.Get();
              PostfixForm[j++] = ' ';
              st.Pop();
            }
          st.Push(c);
        }
    }

  while (!st.IsEmpty())
    {
      PostfixForm[j++] = st.Get();
      PostfixForm[j++] = ' ';
      st.Pop();
    }
  PostfixForm[j] = '\0';
  return 1;
}

double TFormula::FormulaCalculator()
{
  if (strlen(PostfixForm) == 0)
    {
      throw "Postfix form not built";
    }

  TStack<double> st(100);
  int len = strlen(PostfixForm);
  
  for (int i = 0; i < len; i++)
    {
      char c = PostfixForm[i];
      if (c == ' ') continue;

      if (isdigit(c) || c == '.')
        {
          char numStr[20];
          int k = 0;
          while (i < len && (isdigit(PostfixForm[i]) || PostfixForm[i] == '.'))
            {
              numStr[k++] = PostfixForm[i++];
            }
          numStr[k] = '\0';
          st.Push(atof(numStr));
          i--;
        }
      else if (c == '+' || c == '-' || c == '*' || c == '/')
        {
          if (st.IsEmpty()) throw "Not enough operands";
          double b = st.Get();
          st.Pop();
          
          if (st.IsEmpty()) throw "Not enough operands";
          double a = st.Get();
          st.Pop();
          
          double res;
          switch (c)
            {
            case '+': res = a + b; break;
            case '-': res = a - b; break;
            case '*': res = a * b; break;
            case '/':
              if (b == 0.0) throw "Division by zero";
              res = a / b;
              break;
            default: throw "Unknown operator";
            }
          st.Push(res);
        }
    }
  
  if (st.IsEmpty()) throw "No result";
  double result = st.Get();
  st.Pop();
  return result;
}