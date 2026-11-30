#include "app.h"
#include <string.h>
#include <ctype.h>
static int match(const char *name,const char *word){char a[64],b[64];int i;for(i=0;name[i]&&i<63;i++)a[i]=(char)tolower((unsigned char)name[i]);a[i]=0;for(i=0;word[i]&&i<63;i++)b[i]=(char)tolower((unsigned char)word[i]);b[i]=0;return strstr(a,b)!=NULL;}
void recommend(int id){int f=findFood(id);if(f<0){puts("Food not found.");return;}
 const char *names[4]={0};int n=0;const char *s=foods[f].name;
 if(match(s,"burger")){names[n++]="French Fries";names[n++]="Cold Drink";names[n++]="Coffee";}
 else if(match(s,"pizza")){names[n++]="Garlic Bread";names[n++]="Cold Drink";}
 else if(match(s,"chole")){names[n++]="Lassi";names[n++]="Gulab Jamun";}
 else if(match(s,"samosa")){names[n++]="Tea";names[n++]="Cold Drink";}
 else if(match(s,"maggi")||match(s,"momos")){names[n++]="Cold Drink";names[n++]="French Fries";}
 else if(match(s,"sandwich")){names[n++]="Coffee";names[n++]="French Fries";}
 else if(match(s,"pav bhaji")){names[n++]="Buttermilk";names[n++]="Lassi";}
 else if(match(s,"dosa")||match(s,"idli")){names[n++]="Sambar";names[n++]="Chutney";}
 else if(match(s,"paratha")){names[n++]="Curd";names[n++]="Pickle";}
 else if(match(s,"biryani")){names[n++]="Raita";names[n++]="Papad";}
 else if(match(s,"rajma")){names[n++]="Papad";names[n++]="Curd";}
 else if(match(s,"pasta")){names[n++]="Garlic Bread";names[n++]="Cold Drink";}
 else if(match(s,"ice cream")){names[n++]="Chocolate Brownie";names[n++]="Gulab Jamun";}
 else {names[n++]="Cold Drink";names[n++]="Tea";names[n++]="French Fries";}
 int suggested[4],count=0;puts("\nSuggested pairings (available, not already in cart):");
 for(int j=0;j<n;j++)for(int i=0;i<foodCount;i++)if(strcmp(foods[i].name,names[j])==0&&foods[i].available&&foods[i].id!=id&&!cartQuantity(foods[i].id)){printFood(foods[i]);suggested[count++]=foods[i].id;break;}
 if(!count){puts("No eligible suggestions right now.");return;}
 int choice=readInt("Enter suggested food ID to add (0 to skip): ");if(choice==0)return;
 for(int i=0;i<count;i++)if(choice==suggested[i]){puts(addToCart(choice,1)?"Suggestion added!":"Could not add.");return;}
 puts("Not a suggested ID.");
}
