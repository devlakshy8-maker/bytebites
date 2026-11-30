#include "app.h"
#include <string.h>
#include <ctype.h>
void printFood(Food f){printf("%-4d %-23.23s Rs.%-5d %-14s %s\n",f.id,f.name,f.price,categories[f.category-1],f.available?"Available":"Unavailable");}
void showMenu(void){puts("\nID   Food Name               Price    Category       Status");puts("--------------------------------------------------------------------------");for(int i=0;i<foodCount;i++)printFood(foods[i]);}
void browseCategories(void){for(int i=0;i<7;i++)printf("%d. %s\n",i+1,categories[i]);int c=readInt("Category: ");if(c<1||c>7){puts("Invalid category.");return;}for(int i=0;i<foodCount;i++)if(foods[i].category==c)printFood(foods[i]);}
static int containsIgnoreCase(const char *s,const char *q){for(;*s;s++){const char *a=s,*b=q;while(*a&&*b&&tolower((unsigned char)*a)==tolower((unsigned char)*b)){a++;b++;}if(!*b)return 1;}return 0;}
void searchFood(void){char q[64];readLine("Search by name or ID: ",q,sizeof(q));if(!*q){puts("Enter a search term.");return;}int found=0;for(int i=0;i<foodCount;i++){char id[16];snprintf(id,sizeof(id),"%d",foods[i].id);if(containsIgnoreCase(foods[i].name,q)||strcmp(id,q)==0){printFood(foods[i]);found=1;}}if(!found)puts("No matching food found.");}
