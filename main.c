#include "app.h"
#include <stdlib.h>
#include <string.h>
Food foods[MAX_ITEMS]; int foodCount=0;
CartItem cart[MAX_CART]; int cartCount=0;
Offer offers[MAX_OFFERS]; int offerCount=0;
const char *categories[7]={"Burgers","Pizza","Indian Food","Chinese Food","Snacks","Beverages","Desserts"};
void readLine(const char *prompt,char *out,int size){
    int ch; printf("%s",prompt); fflush(stdout);
    if(!fgets(out,size,stdin)){out[0]='\0';return;}
    if(!strchr(out,'\n')){while((ch=getchar())!='\n' && ch!=EOF){}}
    out[strcspn(out,"\r\n")]=0;
}
int readInt(const char *prompt){char line[100],extra; int x;
    readLine(prompt,line,sizeof(line));
    if(sscanf(line," %d %c",&x,&extra)==1)return x;
    return -999;
}
void pauseScreen(void){char s[8];readLine("\nPress Enter to continue...",s,sizeof(s));}
int findFood(int id){for(int i=0;i<foodCount;i++)if(foods[i].id==id)return i;return -1;}
int cartQuantity(int id){for(int i=0;i<cartCount;i++)if(cart[i].id==id)return cart[i].qty;return 0;}
int addToCart(int id,int qty){int f=findFood(id);
    if(f<0||!foods[f].available||qty<1||qty>100)return 0;
    for(int i=0;i<cartCount;i++)if(cart[i].id==id){if(cart[i].qty+qty>100)return 0;cart[i].qty+=qty;return 1;}
    if(cartCount>=MAX_CART)return 0;
    cart[cartCount++]=(CartItem){id,qty};return 1;
}
void studentMenu(void){int c; do{
    printf(CYAN "\n========== STUDENT SECTION ==========\n" RESET);
    printf("1. View Food Menu\n2. Browse Categories\n3. Search Food\n4. Add Food to Cart\n5. Smart Recommendations\n6. Combo Offers\n7. Add Combo to Cart\n8. View Cart\n9. Change Quantity\n10. Remove Item\n11. Checkout\n12. Back to Home\n");
    c=readInt("Choose: ");
    switch(c){case 1:showMenu();break;case 2:browseCategories();break;case 3:searchFood();break;
    case 4:{int id=readInt("Food ID: "),q=readInt("Quantity: ");if(addToCart(id,q)){puts(GREEN "Added to cart!" RESET);recommend(id);}else puts(RED "Invalid/unavailable food or quantity." RESET);break;}
    case 5:recommend(readInt("Enter food ID for suggestions: "));break;
    case 6:listOffers();break;case 7:addOfferToCart();break;case 8:showCart();break;
    case 9:changeQuantity();break;case 10:removeFromCart();break;case 11:checkout();break;
    case 12:break;default:puts("Invalid choice.");}
    if(c!=12)pauseScreen();
}while(c!=12);}
int main(void){loadData();int c;do{
    printf(YELLOW "\n=============================================\n          B Y T E B I T E S\n    SMART CANTEEN MANAGEMENT SYSTEM\n=============================================\n" RESET);
    puts("Your Campus. Your Cravings. One Smart Bite.\n1. Student Section\n2. Admin Panel\n3. Exit");
    c=readInt("Enter your choice: ");
    if(c==1)studentMenu();else if(c==2)adminPanel();else if(c!=3)puts("Invalid choice.");
}while(c!=3);puts(GREEN "Thanks for using ByteBites!" RESET);return 0;}
