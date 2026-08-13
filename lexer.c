#include "lexer.h"
#include "keyword.h"
#include "operator.h"
#include<string.h>
#include<stdio.h>

void lexical_analyzer(FILE *fptr)
{
    
    int ch;
    char word[100];
    int pos =0;
  ch =  fgetc(fptr);
   
 
    while(ch!=EOF)
    {
        

         if(ch==' '|| ch=='\n'|| ch=='\t'|| ch=='\r')
  {
    ch = fgetc(fptr);
    continue;
  }
  else if(ch=='#')
  {
     while(ch != '\n' && ch != EOF)
    {
        ch = fgetc(fptr);
    }
      ch = fgetc(fptr);
        continue;
}
  
  
    else if((ch>='a'&&ch<='z') || (ch >='A' && ch<='Z') || (ch =='_') )
     {
    
    while((ch>='a'&&ch<='z') || (ch >='A' && ch<='Z') || (ch =='_') || (ch>='0' && ch <='9'))
{
    word[pos]=ch;
    pos++;
    ch= fgetc(fptr);
}
     
  

word[pos]='\0';
     

int flag =0;
if(pos > 0)
{
for(int i=0;i<10;i++)
{
    if(strcmp(word,keyword[i])==0)
    {
        flag=1;
        break;
    }
}

if(flag==1)
 {
        printf("KEYWORD : %s\n",word);
 }
 else
 {
    printf("IDENTIFIER : %s\n",word);
 }

        pos =0;
}
}

      
   
      else if(ch>='0' &&ch<='9' )
        {
             char num[100];
       int index=0,dot_count=0;
            while(( ch>='0' && ch<='9')|| (ch=='.' && dot_count== 0) )
            {
                if(ch=='.')
                {
                dot_count++;
                }
            num[index]=ch;
            index++;
            ch = fgetc(fptr);
            }
             num[index]='\0';
            printf(" NUMBER : %s\n",num);  
        }


            else if(ch=='/')
    {
        ch = fgetc(fptr);
        if(ch=='/')
        {
             while(ch!='\n'  && ch!=EOF)
             {
                  ch = fgetc(fptr);
             }
        }
        else if(ch=='*')
        {
             while(ch!=EOF)
             {
                if(ch=='*')
                {
                ch = fgetc(fptr);  
                
                if(ch=='/')
                {
                    break;
                }
            }
                ch=fgetc(fptr);
             }
        }
    }
        else if(ch=='+'||ch=='-'||ch=='*'||ch=='/'||ch=='='|| ch=='%'||
             ch=='!' || ch=='<' || ch=='>' || ch=='&' || ch=='|')
{
    char op[3];
    int pos =0;
    op[pos]=ch;
    pos++;
    ch = fgetc(fptr);
                                        
    
        op[pos]=ch;
        pos++;
        op[pos]='\0';
     int flag =0;
    for(int i=0;i<30;i++)
    {
        
    if(strcmp(op,operators[i])==0)
    {
        
            flag =1;
            break;
    }
    }

    if(flag==0)
    {
        printf("OPERATOR : %c\n",op[0]);
        ungetc(op[1],fptr);
    }
    if(flag ==1)
    {
        printf("OPERATOR : %s\n",op);
        ch=fgetc(fptr);
    }
    
}

   else if(ch =='{' ||ch=='}' || ch=='('||ch==')' || ch=='['|| ch==']'||ch==';' || ch==',')
    {
        
        printf("SPECIAL SYMBOL : %c\n",ch);
        ch=fgetc(fptr);
         

    }
    else if(ch=='"')
    {
        char str[100];
        int i=0;
         ch=fgetc(fptr);
        while(ch!='"' &&  ch!=EOF)
        {
            if(ch=='\\')
            {
            str[i]=ch;
            i++;
             ch=fgetc(fptr);
            str[i]=ch;
            i++;
            }
            else
            {
              str[i]=ch;
              i++;
            }
         ch=fgetc(fptr);

        }

        str[i]='\0';
        printf("STRING : %s\n", str);
        ch=fgetc(fptr);

    }
    else if(ch=='\'')
        {
            char character[5];
            int ind=0;
            ch =fgetc(fptr);
            character[ind]=ch;
            ind++;
            character[ind]='\0';
            ch = fgetc(fptr);

       if(ch=='\'')
       {
            printf("CHARACTER : %s\n",character);
            ch=fgetc(fptr);

        }
    else
   {
      printf("Invalid character literal\n");
  }
   
}
else
{
    printf("INVALID TOKEN : %c\n", ch);
    ch=fgetc(fptr);
}
    }
}
    
         

    

           

      
        



  
    