#include<stdio.h>
#include<string.h>

#define MAXINPUT 1024

typedef enum{
    CALC_OK         = 0,
    CALC_DIVZERO    = 1,
    CALC_SYNTAX     = 2,
    CALC_BADCHAR    = 3,
    CALC_TRAILING   = 4,
    CALC_OVERFLOW   = 5
} Error;

void print_error(Error err)
{
    switch (err)
    {
        case CALC_OK        :break;
        case CALC_DIVZERO   :printf("error: divzero\n");break;
        case CALC_SYNTAX    :printf("error: syntax\n");break;
        case CALC_BADCHAR   :printf("error: badchar\n");break;
        case CALC_TRAILING  :printf("error: trailing\n");break;
        case CALC_OVERFLOW  :printf("error: overflow\n");break;
    }
}

void skip_space(const char *s,size_t *pos)
{
    if(!s) return;
    while(s[*pos]==' ' || s[*pos]=='\n' || s[*pos]=='\t'){
        (*pos)++;
    }
}

int is_digit(char c)
{
    return c>='0' && c<='9';
}

Error parse_number(const char *s,size_t *pos,double *out)
{
    if(!is_digit(s[*pos])) return CALC_SYNTAX;

    double n=0;
    while(is_digit(s[*pos])){
        n=n*10+(s[*pos]-'0');
        (*pos)++;
    }
    *out=n;
    if(s[*pos]=='.'){
        (*pos)++;
        n=0;
        double power=1.0;
        if(!is_digit(s[*pos])) return CALC_SYNTAX;
        while(is_digit(s[*pos])){
            power*=10;
            n+=(s[*pos]-'0')/power;
            (*pos)++;
        }
        *out+=n;
    }
    return CALC_OK;
}

Error parse_factor(const char *s,size_t *pos,double *out)
{
    Error parse_expr(const char *s,size_t *pos,double *out);

    skip_space(s,pos);
    char c=s[*pos];

    if(is_digit(c)){
        return parse_number(s,pos,out);;
    }

    if(c=='('){
        (*pos)++;
        Error rc=parse_expr(s,pos,out);
        if(rc!=CALC_OK) return rc;
        skip_space(s,pos);
        if(s[*pos]!=')') return CALC_SYNTAX;
        (*pos)++;
        return CALC_OK;
    }

    if(c=='+'){
        (*pos)++;
        Error rc=parse_factor(s,pos,out);
        if(rc!=CALC_OK) return rc;
        return CALC_OK;
    }

    if(c=='-'){
        (*pos)++;
        Error rc=parse_factor(s,pos,out);
        if(rc!=CALC_OK) return rc;
        *out=-*out;
        return CALC_OK;
    }

    if(c=='\0' || c==')') return CALC_SYNTAX;
    if(c=='+' || c=='-' || c=='*' || c=='/' || c=='.') return CALC_SYNTAX;
    return CALC_BADCHAR;
}

Error parse_term(const char *s,size_t *pos,double *out)
{
    Error rc=parse_factor(s,pos,out);
    if(rc!=CALC_OK) return rc;

    double right;
    while(1){
        skip_space(s,pos);
        char c=s[*pos];
        if(c!='*' && c!='/') break;
        (*pos)++;
        
        rc=parse_factor(s,pos,&right);
        if(rc!=CALC_OK) return rc;

        if(c=='*') *out=*out * right;
        if(c=='/'){
            if(right == 0) return CALC_DIVZERO;
            *out=*out / right;
        }
    }

    return CALC_OK;
}

Error parse_expr(const char *s,size_t *pos,double *out)
{
    Error rc=parse_term(s,pos,out);
    if(rc!=CALC_OK) return rc;
    
    double right;
    while(1){
        skip_space(s,pos);
        char c=s[*pos];
        if(c!='+' && c!='-') break;
        (*pos)++;
        
        rc=parse_term(s,pos,&right);
        if(rc!=CALC_OK) return rc;

        if(c=='+') *out=*out + right;
        if(c=='-') *out=*out - right;
    }

    return CALC_OK;
}

int main()
{
    size_t maxin=MAXINPUT+1;
    char s[maxin];
    if(fgets(s,maxin,stdin)==NULL) return 0;

    size_t pos=0;
    skip_space(s,&pos);
    if(s[pos]=='\0'){
        print_error(CALC_SYNTAX);
        return 1;
    }

    double out;
    Error rc=parse_expr(s,&pos,&out);
    if(rc!=CALC_OK){
        print_error(rc);
        return 1;
    }
    skip_space(s,&pos);
    if(s[pos]!='\0'){
        print_error(CALC_TRAILING);
        return 1;
    }

    printf("%.9f\n",out);
    return 0;
}