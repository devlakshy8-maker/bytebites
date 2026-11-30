#include "app.h"
#include <time.h>
#include <stdlib.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#endif
static void makeDir(const char *p){
#ifdef _WIN32
 _mkdir(p);
#else
 mkdir(p,0755);
#endif
}
static void billTo(FILE *out,int id,int subtotal,int comboDisc,int otherDisc,double gst,double total){
 time_t now=time(NULL);struct tm *t=localtime(&now);char date[64]="";if(t)strftime(date,sizeof(date),"%d-%b-%Y %H:%M",t);
 fprintf(out,"\n============= BYTEBITES =============\nOrder ID: %d\nDate: %s\n",id,date);
 fprintf(out,"%-23s %4s %7s %8s\n","Food","Qty","Rate","Amount");
 for(int i=0;i<cartCount;i++){int k=findFood(cart[i].id);if(k>=0)fprintf(out,"%-23.23s %4d %7d %8d\n",foods[k].name,cart[i].qty,foods[k].price,cart[i].qty*foods[k].price);}
 fprintf(out,"-------------------------------------\nSubtotal: Rs.%d\nCombo savings: Rs.%d\nOther savings: Rs.%d\nGST (5%%): Rs.%.2f\nTOTAL: Rs.%.2f\nTotal savings: Rs.%d\n",subtotal,comboDisc,otherDisc,gst,total,comboDisc+otherDisc);
 fprintf(out,"Thank you for ordering at ByteBites!\n=====================================\n");
}
void checkout(void){if(!cartCount){puts("Cart empty.");return;}int sub=0,comboDiscount=0,otherDiscount=0;
 for(int i=0;i<cartCount;i++){int k=findFood(cart[i].id);if(k<0||!foods[k].available){puts("An item in your cart is unavailable. Please remove it.");return;}sub+=foods[k].price*cart[i].qty;}
 /* Count eligible combo bundles using remaining quantities, so each unit gets a combo discount at most once. */
 int remaining[MAX_CART];for(int i=0;i<cartCount;i++)remaining[i]=cart[i].qty;
 for(int o=0;o<offerCount;o++)if(offers[o].active){int indices[3],possible=100,price=0;for(int j=0;j<offers[o].count;j++){indices[j]=-1;for(int i=0;i<cartCount;i++)if(cart[i].id==offers[o].ids[j])indices[j]=i;if(indices[j]<0){possible=0;break;}if(remaining[indices[j]]<possible)possible=remaining[indices[j]];int k=findFood(offers[o].ids[j]);if(k<0){possible=0;break;}price+=foods[k].price;}
 if(possible>0){comboDiscount+=possible*((price*offers[o].discount+50)/100);for(int j=0;j<offers[o].count;j++)remaining[indices[j]]-=possible;}}
 /* Student special: 5% for orders Rs.300+, and minimum-order offer: extra Rs.20 for Rs.500+. */
 int afterCombo=sub-comboDiscount;
 if(afterCombo>=300)otherDiscount+=(afterCombo*5+50)/100;
 if(afterCombo>=500)otherDiscount+=20;
 /* BOGO on Tea: every second tea free, but only on units not already consumed by a combo. */
 for(int i=0;i<cartCount;i++){int k=findFood(cart[i].id);if(k>=0&&foods[k].id==17)otherDiscount+=(remaining[i]/2)*foods[k].price;}
 if(otherDiscount>afterCombo)otherDiscount=afterCombo;
 double taxable=afterCombo-otherDiscount,gst=taxable*0.05,total=taxable+gst;
 int confirm=readInt("Confirm checkout? 1=Yes, 0=No: ");if(confirm!=1){puts("Checkout cancelled.");return;}
 makeDir("receipts");makeDir("data");
 int id=(int)time(NULL);
 char path[128];int suffix=0;FILE *f=NULL;
 do {
     snprintf(path,sizeof(path),"receipts/order_%d_%d.txt",id,suffix++);
     f=fopen(path,"r");
     if(f)fclose(f);
 } while(f && suffix<1000);
 if(f){puts("Cannot allocate unique receipt filename.");return;}
 billTo(stdout,id,sub,comboDiscount,otherDiscount,gst,total);
 f=fopen(path,"w");if(f){billTo(f,id,sub,comboDiscount,otherDiscount,gst,total);fclose(f);printf(GREEN "Receipt saved: %s\n" RESET,path);}else puts("Could not save receipt.");
 saveOrder(id,total);cartCount=0;
}
