#include "app.h"
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#endif
static void ensureData(void){
#ifdef _WIN32
 _mkdir("data");
#else
 mkdir("data",0755);
#endif
}
void saveMenu(void){ensureData();FILE *f=fopen("data/menu.txt","w");if(!f){puts("Cannot save menu.");return;}for(int i=0;i<foodCount;i++)fprintf(f,"%d|%s|%d|%d|%d\n",foods[i].id,foods[i].name,foods[i].price,foods[i].category,foods[i].available);fclose(f);}
void saveOffers(void){ensureData();FILE *f=fopen("data/offers.txt","w");if(!f){puts("Cannot save offers.");return;}for(int i=0;i<offerCount;i++){Offer o=offers[i];fprintf(f,"%d|%s|%d|%d|%d|%d|%d|%d\n",o.id,o.name,o.count,o.ids[0],o.ids[1],o.ids[2],o.discount,o.active);}fclose(f);}
void loadData(void){ensureData();FILE *f=fopen("data/menu.txt","r");if(f){char line[256];while(fgets(line,sizeof(line),f)&&foodCount<MAX_ITEMS){Food a;if(sscanf(line,"%d|%63[^|]|%d|%d|%d",&a.id,a.name,&a.price,&a.category,&a.available)==5&&a.category>=1&&a.category<=7)foods[foodCount++]=a;}fclose(f);}
 f=fopen("data/offers.txt","r");if(f){char line[256];while(fgets(line,sizeof(line),f)&&offerCount<MAX_OFFERS){Offer a;if(sscanf(line,"%d|%63[^|]|%d|%d|%d|%d|%d|%d",&a.id,a.name,&a.count,&a.ids[0],&a.ids[1],&a.ids[2],&a.discount,&a.active)==8&&a.count>=2&&a.count<=3)offers[offerCount++]=a;}fclose(f);}
}
void saveOrder(int orderId,double total){ensureData();FILE *f=fopen("data/orders.txt","a");if(!f){puts("Could not save order history.");return;}fprintf(f,"%d|%.2f\n",orderId,total);fclose(f);}
void salesReport(void){FILE *f=fopen("data/orders.txt","r");if(!f){puts("No previous orders.");return;}int id,count=0;double total,sum=0;puts("\nOrder ID          Total");while(fscanf(f,"%d|%lf",&id,&total)==2){printf("%-18d Rs.%.2f\n",id,total);count++;sum+=total;}fclose(f);printf("Orders: %d | Total sales: Rs.%.2f\n",count,sum);}
