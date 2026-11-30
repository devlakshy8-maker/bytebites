#ifndef APP_H
#define APP_H
#include <stdio.h>
#define MAX_ITEMS 100
#define MAX_CART 100
#define MAX_OFFERS 12
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define CYAN "\033[36m"
#define RESET "\033[0m"
typedef struct {int id,price,category,available; char name[64];} Food;
typedef struct {int id,qty;} CartItem;
typedef struct {int id, count, ids[3], discount,active; char name[64];} Offer;
extern Food foods[MAX_ITEMS]; extern int foodCount;
extern CartItem cart[MAX_CART]; extern int cartCount;
extern Offer offers[MAX_OFFERS]; extern int offerCount;
extern const char *categories[7];
int readInt(const char *prompt); void readLine(const char *prompt,char *out,int size); void pauseScreen(void);
int findFood(int id); int cartQuantity(int id); int addToCart(int id,int qty); void printFood(Food f);
void loadData(void); void saveMenu(void); void saveOffers(void); void saveOrder(int orderId,double total); void salesReport(void);
void showMenu(void); void browseCategories(void); void searchFood(void); void studentMenu(void);
void recommend(int foodId); void listOffers(void); void addOfferToCart(void);
void showCart(void); void changeQuantity(void); void removeFromCart(void); void checkout(void);
void adminPanel(void);
#endif
