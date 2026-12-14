#include<stdio.h>
#include<string.h>

#define MAXINPUT 1024

static long long ans=0;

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

Error parse_number(const char *s,size_t *pos,long long *out)
{
    if(!is_digit(s[*pos])) return CALC_SYNTAX;

    long long n=0;
    while(is_digit(s[*pos])){
        n=n*10+(s[*pos]-'0');
        (*pos)++;
    }
    *out=n;

    return CALC_OK;
}

Error parse_factor(const char *s,size_t *pos,long long *out)
{
    Error parse_expr(const char *s,size_t *pos,long long *out);

    skip_space(s,pos);
    char c=s[*pos];

    if(is_digit(c)){
        return parse_number(s,pos,out);;
    }

    if(c=='@'){
        *out=ans;
        (*pos)++;
        return CALC_OK;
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
    if(c=='+' || c=='-' || c=='*' || c=='/') return CALC_SYNTAX;
    return CALC_BADCHAR;
}

Error parse_term(const char *s,size_t *pos,long long *out)
{
    Error rc=parse_factor(s,pos,out);
    if(rc!=CALC_OK) return rc;

    long long right;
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

Error parse_expr(const char *s,size_t *pos,long long *out)
{
    Error rc=parse_term(s,pos,out);
    if(rc!=CALC_OK) return rc;
    
    long long right;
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

int is_exit(char *s,size_t *pos)
{
    skip_space(s,pos);
    if(s[*pos]=='e') (*pos)++;
    if(s[*pos]=='x') (*pos)++;
    if(s[*pos]=='i') (*pos)++;
    if(s[*pos]=='t') return 1;
    return 0;
}

int main()
{
    size_t maxin=MAXINPUT+1;
    char s[maxin];
    long long out;
    size_t pos=0;
    size_t len;

    while(1){
        if(fgets(s,maxin,stdin)==NULL) break;
        len=strlen(s);
        if(len==0) continue;
        if(s[len-1]=='\n'){
            s[len-1]='\0';
            if(strlen(s)==0) continue;
        }
        if(is_exit(s,&pos)) break;

        pos=0;
        skip_space(s,&pos);
        if(s[pos]=='\0'){
            print_error(CALC_SYNTAX);
            continue;
        }

        Error rc=parse_expr(s,&pos,&out);
        if(rc!=CALC_OK){
            print_error(rc);
            continue;
        }
        skip_space(s,&pos);
        if(s[pos]!='\0'){
            print_error(CALC_TRAILING);
            continue;
        }

        ans=out;
        printf("%lld\n",out);
    }
    return 0;
}