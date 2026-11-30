#include "app.h"
#include <string.h>
void adminPanel(void){char password[64];readLine("Admin password: ",password,sizeof(password));if(strcmp(password,"byte123")!=0){puts(RED "Incorrect password." RESET);return;}
 int c;do{puts("\n========== ADMIN PANEL ==========\n1. Add Food\n2. Update Price\n3. Toggle Availability\n4. Delete Food\n5. View Menu\n6. View Combo Offers\n7. Modify Combo Discount\n8. View Orders & Sales\n9. Back");c=readInt("Choose: ");
 if(c==1){if(foodCount>=MAX_ITEMS){puts("Menu full.");continue;}Food f;f.id=readInt("New food ID: ");if(f.id<1||findFood(f.id)>=0){puts("Invalid/duplicate ID.");continue;}readLine("Food name: ",f.name,sizeof(f.name));if(!*f.name||strchr(f.name,'|')){puts("Invalid name.");continue;}f.price=readInt("Price (Rs.): ");f.category=readInt("Category (1-7): ");f.available=1;if(f.price<=0||f.category<1||f.category>7){puts("Invalid price/category.");continue;}foods[foodCount++]=f;saveMenu();puts("Food added.");}
 else if(c==2){int id=readInt("Food ID: "),k=findFood(id);if(k<0){puts("Not found.");continue;}int p=readInt("New price: ");if(p<=0){puts("Invalid price.");continue;}foods[k].price=p;saveMenu();puts("Price updated.");}
 else if(c==3){int k=findFood(readInt("Food ID: "));if(k<0){puts("Not found.");continue;}foods[k].available=!foods[k].available;saveMenu();puts("Availability updated.");}
 else if(c==4){int id=readInt("Food ID: "),k=findFood(id);if(k<0){puts("Not found.");continue;}for(int i=k;i<foodCount-1;i++)foods[i]=foods[i+1];foodCount--;saveMenu();puts("Food deleted.");}
 else if(c==5)showMenu();else if(c==6)listOffers();
 else if(c==7){int id=readInt("Combo ID: "),found=0;for(int i=0;i<offerCount;i++)if(offers[i].id==id){int d=readInt("Discount percentage (0-50): ");if(d<0||d>50){puts("Invalid discount.");break;}offers[i].discount=d;saveOffers();puts("Discount updated.");found=1;break;}if(!found)puts("No update made.");}
 else if(c==8)salesReport();else if(c!=9)puts("Invalid choice.");
 if(c!=9)pauseScreen();
 }while(c!=9);
}
