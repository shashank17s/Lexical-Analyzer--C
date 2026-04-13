#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include "tokens.h"


static char *operators[21] = { "==", "+=", "-=", "*=", "/=", "%=", "++", "--", "!=", "<=", ">=",
                               "<<", ">>", "&=", "|=", "^=", "&&", "||", "->", "<<=", ">>="
                               };  

static char *keywords[32] = {
                           "auto", "break", "case", "char", "const", "continue",
                           "default", "do", "double","else", "enum", "extern",
                           "float", "for","goto", "if", "int","long","register", 
                           "return","short", "signed", "sizeof", "static", "struct", "switch", 
                           "typedef", "union", "unsigned", "void", "volatile", "while"
                           };


static int line_count =1;
static char word[1024];
static int line_bracket =0;
static char symbols=0;

//This function checks how many times a character appears in a string.
int countcharacter(char *ptr, char ch)
{
    int i=0, count = 0;
    while(ptr[i] !='\0')
    {
        if(ptr[i] == ch)
            count++;
        i++;
    }
    return count;
}

// reading and ignoring single-line comments, multi-line comments,pre-processive directive.
void skip_and_tokenize(FILE *input_file)
{
    char ch, next;

    while((ch = getc(input_file)) != EOF)
    {
        //Preprocessor
        if(ch == '#')
        {
            while((ch = getc(input_file)) != '\n' && ch != EOF);
            continue;
        }
        //Comments
        if(ch == '/')
        {
            next = getc(input_file);
            // single-line
            if(next == '/')
            {
                while((ch = getc(input_file)) != '\n' && ch != EOF);
                continue;
            }
            // multi-line
            else if(next == '*')
            {
                int flag =0;
                while(1)
                {
                    ch = getc(input_file);
                    if(ch == '*' && (next = getc(input_file)) == '/')
                    {
                        flag =1;
                        break;
                    }
                }
                if(flag == 0)
                {
                    printf("\033[31mError: unterminated comment '*/.\033[0m\n");
                    fclose(input_file);
                    return;
                }
                continue;
            }
            else
            {
                
                ungetc(next, input_file);
                tokenizer(ch, input_file);
                continue;
            }
        }
        tokenizer(ch, input_file);
    }
    if(symbols> 0)
      printf("\033[31mError: Missing closing bracket(s) like ')', '}', or ']'.\033[0m\n");
    else if(symbols < 0)
      printf("\033[31mError: Missing opening bracket(s) like '(', '{', or '['.\033[0m\n");
}

//main tokenization function.
void tokenizer(char ch,FILE *fp)
{
    if(ch == ' ' || ch == '\t')
        return;

    else if(ch == '\n')
    {
        if(line_bracket > 0)
        {
            printf("\033[31mLine %d Error: Unmatched opening brackets.\033[0m\n", line_count);
        }
        else if(line_bracket < 0)
        {
            printf("\033[31mLine %d Error: Unmatched closing brackets.\033[0m\n", line_count);
        }

        line_bracket = 0;
        line_count++;
        return;
    }

   if(isalnum(ch) || ch == '"'|| ch == '_' ||ch == '\'')
   {
      check_keyword(ch,fp);
   }
   else if(strchr("+/-%=~!&|^*><", ch))
   {
        check_operator(ch, fp);
        return;
   }    
   else if(strchr("(){}[];,", ch))
   {
        check_symbol(ch, fp);
        return;
   }
   else 
   {
        printf("\033[31mLine %d Error: Invalid character '%c'.\033[0m\n", line_count, ch);
        return;
   }
}

//Logic to check keyword.
void check_keyword(char ch,FILE* fp)
{
   int i = 0,len =0;

    // Check if string literal starts
    if (ch == '"')
    {
        char next;
        int closed = 0;

        word[i] = ch;
        i++;

        // Read characters one by one
        while (1)
        {
            next = getc(fp);

            // End of file
            if (next == EOF)
                break;

            word[i] = next;
            i++;

            // If closing quote found
            if (next == '"')
            {
                closed = 1;
                break;
            }

            // If new line comes before closing quote
            if (next == '\n')
            {
                line_count++;   // update line count
                break;
            }
        }

        word[i] = '\0';

        if (closed)
        {
            printf("%-15s: %s\n", "Literal", word);
        }
        else
        {
            printf("\033[31mLine : %d : error : missing terminating '\"'\033[0m\n", line_count);
            printf("%s\n", word);
        }
        return;
    }

   else if(ch == '\'')
    {
        word[i++] = ch;
        char next;
        int closed = 0;

        while((next = getc(fp)) != EOF)
        {
            word[i] = next;
            i++;
            if(next == '\'')
            {
                closed = 1;
                break;
            }
            if(next == '\n')
                break;
        }
        word[i] = '\0';

        if(!closed)
        {
            printf("\033[31mLine :%d error : missing terminating character '%c'.\033[0m\n %15s\n",line_count,'\'',word);
            return;
        }
        len = strlen(word);
        if(len == 3 && word[2] == '\'')
        {
          printf("%-15s: %s\n","Literal",word);
          return;
        }
        else if(len == 4 && word[1] == '\\' && word[3] == '\'')
        {
          printf("%-15s: %s\n","Literal",word);
          return;
        }
        else 
       {
         printf("\033[31mLine :%d error : Invalid character constant.\033[0m\n%20s\n",line_count,word);
         return;
       }
    }
   else if(isalpha(ch) || isdigit(ch) || ch == '_' || ch == '.')
    {
        char next;
        word[i++] = ch;
        while((next = getc(fp)) != EOF)
        {
            if(isalpha(next) || isdigit(next) || next == '_' || next == '.')
            {
                word[i++] = next;
            }
            else
            {
                ungetc(next, fp);
                break;
            }
        }
        word[i] = '\0';
    }

    if(isdigit(word[0]))
    {
        check_constant(word, fp);
        return;
    }
    if(!(isalpha(word[0]) || word[0] == '_'))
   {
     printf("\033[31mLine :%d error : Invalid identifier.\033[0m\n%15s\n",line_count,word);
     return;
   }
    int j =1;
    while(word[j])
    {
        if(!(isalpha(word[j]) || word[j] == '_' ))
        {
            printf("\033[31mLine :%d error : Unknown type name.\033[0m\n%15s\n",line_count,word);
            return;
        }
        j++;
    }
    int k=0;
    for(k=0; k<32; k++)
    {
        if(strcmp(word,keywords[k]) == 0)
        {
            printf("%-15s: %s\n","Keyword",word);
            return;
        }
    }  
    if(k==32)
        printf("%-15s: %s\n","Identifier",word);
    return;
}

//Logic to check constant.
void check_constant(char *words, FILE *fp)
{
    int i, dotCount;

    // Case 1: starts with 0
    if (words[0] == '0')
    {
        // Binary number
        if (words[1] == 'b' || words[1] == 'B')
        {
            for (i = 2; words[i] != '\0'; i++)
            {
                if (words[i] != '0' && words[i] != '1')
                {
                    printf("\033[31mLine %d: '%c' not valid in binary number.\033[0m\n %15s\n", line_count, words[i], words);
                    return;
                }
            }
            printf("%-15s: %s\n", "Constant", words);
            return;
        }

        // Hexadecimal number
        if (words[1] == 'x' || words[1] == 'X')
        {
            for (i = 2; words[i] != '\0'; i++)
            {
                if (!isdigit(words[i]) && !strchr("abcdefABCDEF", words[i]))
                {
                    printf("\033[31mLine %d: '%c' is not allowed in hex value.\033[0m\n %15s\n", line_count, words[i], words);
                    return;
                }
            }
            printf("%-15s: %s\n", "Constant", words);
            return;
        }

        // Float or Octal
        dotCount = countcharacter(words, '.');

        if (dotCount > 1)
        {
            printf("\033[31mLine %d: too many decimal points in number.\033[0m\n %15s\n", line_count, words);
            return;
        }

        // Float
        if (dotCount == 1)
        {
            for (i = 0; words[i] != '\0'; i++)
            {
                if (!isdigit(words[i]) && words[i] != '.')
                {
                    printf("\033[31mLine %d: wrong character '%c' in float.\033[0m\n %15s\n", line_count, words[i], words);
                    return;
                }
            }
            printf("%-15s: %s\n", "Constant", words);
            return;
        }

        // Octal
        if (dotCount == 0)
        {
            for (i = 1; words[i] != '\0'; i++)
            {
                if (words[i] < '0' || words[i] > '7')
                {
                    printf("\033[31mLine %d: '%c' not valid for octal.\033[0m\n %15s\n", line_count, words[i], words);
                    return;
                }
            }
            printf("%-15s: %s\n", "Constant", words);
            return;
        }
    }

    // Case 2: not starting with 0
    dotCount = countcharacter(words, '.');

    if (dotCount > 1)
    {
        printf("\033[31mLine %d: too many decimal points in number.\033[0m\n %15s\n", line_count, words);
        return;
    }

    // Float
    if (dotCount == 1)
    {
        for (i = 0; words[i] != '\0'; i++)
        {
            if (!isdigit(words[i]) && words[i] != '.')
            {
                printf("\033[31mLine %d: invalid '%c' in floating number.\033[0m\n %15s\n", line_count, words[i], words);
                return;
            }
        }
        printf("%-15s: %s\n", "Constant", words);
        return;
    }

    // Integer
    if (dotCount == 0)
    {
        for (i = 0; words[i] != '\0'; i++)
        {
            if (!isdigit(words[i]))
            {
                printf("\033[31mLine %d: '%c' not allowed in integer.\033[0m\n %15s\n", line_count, words[i], words);
                return;
            }
        }
        printf("%-15s: %s\n", "Constant", words);
        return;
    }
}

// logic inorder to check for operator                     
void check_operator(char ch, FILE *fp)
{
       int next = getc(fp);
       int third = getc(fp);

       char optr[4] = {ch,next,third,'\0'};

       if(next == EOF)
        next =0 ;
       if(third == EOF)
        third = 0;

     for(int i = 0; i < 21; i++)
     {
        int len = strlen(operators[i]);
        if(len == 3 && next && third)
          {
             if(strncmp(optr,operators[i],3)==0)
             {
                printf("%-15s: %s\n","Operator",operators[i]);
                return;
             }
          }
          else if(len == 2 && next)
          {
            if(strncmp(optr,operators[i],2)==0)
            {
                printf("%-15s: %s\n","Operator",operators[i]);
                ungetc(third,fp);
                return;
            }
          }
          else if(len ==1)
          {
             if(optr[0] == operators[i][0])
             {
                 printf("%-15s: %c\n","Operator",optr[0]);
                 ungetc(next,fp);
                 if(third)
                 ungetc(third,fp);
                 return;
             }
                   
          }
     }
     printf("%-15s: %c\n","operator",ch);
    
     if(third)
     ungetc(third,fp);
     if(next)
     ungetc(next,fp);
}

//logic to check symbols
void check_symbol(char ch, FILE *fp)
{
    if(ch == '{')
        symbols++;
    else if(ch == '}')
        symbols--;
    else if(ch == '(' || ch == '[')
        line_bracket++;
    else if(ch == ')' || ch == ']')
        line_bracket--;
    printf("%-15s: %c\n","Symbol",ch);

    return;
}