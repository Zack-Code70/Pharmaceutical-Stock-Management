#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>


// Structure for a client

typedef struct {

    int idcl;

    char name[50];

    char add[100];

    int phone;

} Client;


// Structure for a commande

typedef struct {

    int code;
    int clientid;
    int productid;
    int commandeqty;
    int price;
    int total;
    char comdate[15];


} Commande;


// Structure for a product

typedef struct {

    int code;
    char name[50];
    int proqty;
    float price;
    char expdate[15];

} Product;


// Structure for a bill

typedef struct {

    int code;
    int suppid;
    int productid;
    int qty;
    float price;
    float total;
    char billdate[15];
} Bill;


// Structure for a supplier

typedef struct Supplier {

    int supplierid;
    char name[50];
    char add[100];
    int phone;

} Supplier;



void addProduct(FILE *file);
void displayProducts(FILE *file);
void searchProduct(FILE *file);
void updateProduct(FILE *file);
void deleteProduct(FILE *file);

//client function

void addClient(FILE *filec) {
    Client client;
    printf("Enter client details:\n");
    printf("ID: ");
    scanf("%d", &client.idcl);

    // Check if the ID already exists in the file
    rewind(filec); // Move file pointer to the beginning of the file
    int idExists = 0;
    int id;
    char name[50], add[50];
    int phone;
    while (fscanf(filec, "%d %s %s %d", &id, name, add, &phone) == 4) {
        if (id == client.idcl) { // Check if the new ID already exists
            printf("ID already exists. Please enter a unique ID.\n");
            idExists = 1;
            break;
        }
    }

    if (idExists) {
        return;
    }

    printf("Name: ");
    scanf("%s", client.name);
    printf("Address: ");
    scanf("%s", client.add);
    printf("Phone: ");
    scanf("%d", &client.phone);

    fprintf(filec, "%d %s %s %d\n", client.idcl, client.name, client.add, client.phone);
    printf("Client added successfully!\n");
}

void displayClients(FILE *filec) {
    Client client;
    int found=0;
    rewind(filec);
    printf("Client List:\n");
    while (fscanf(filec, "%d %s %s %d", &client.idcl, client.name, client.add, &client.phone) == 4) {
    printf("----------------------------------------------------------------\n");
    printf("ID: %d, Name: %s, Address: %s, Phone: %d\n", client.idcl, client.name, client.add, client.phone);
    found=1;
    }
    if( !found) {
       printf("No Data\n");
    }
    else{
    printf("----------------------------------------------------------------\n");
    }
}

void searchClient(FILE *filec) {
    int id;
    printf("Enter client ID to search: ");
    scanf("%d", &id);

    Client client;
    rewind(filec);
      while (fscanf(filec, "%d %s %s %d", &client.idcl, client.name, client.add, &client.phone) == 4){
        if (client.idcl == id) {
            printf("client found!\n");
            printf("ID: %d, Name: %s, Address: %s, Phone: %d\n", client.idcl, client.name, client.add, client.phone);
            return;
        }
    }
    printf("client not found!\n");
}

void updateClient(FILE *filec) {
    int id;
    int found=0;
    printf("Enter client ID to update: ");
    scanf("%d", &id);

    Client client;
    FILE *tempFile = fopen("temp.txt", "w");
    rewind(filec);
    while (fscanf(filec, "%d %s %s %d", &client.idcl, client.name, client.add, &client.phone) == 4){
        if (client.idcl == id) {
            printf("Client found. Do you want to update this Client? (y/n):");
            char response[3];
            scanf(" %s", response);
            if (response[0] == 'y') {
            printf("Enter new client details:\n");
            printf("client ID: ");
            scanf("%d", &client.idcl);
            printf("Name: ");
            scanf("%s", client.name);
            printf("Address: ");
            scanf("%s", client.add);
            printf("Phone: ");
            scanf("%d", &client.phone);
            printf("Client updated successfully!\n");
            fprintf(tempFile, "%d %s %s %d\n", client.idcl, client.name, client.add, client.phone);
            found=1;
            }
            else if(response[0] == 'n'){
                    printf("Client has not been update!\n");
                    fprintf(tempFile, "%d %s %s %d\n", client.idcl, client.name, client.add, client.phone);
                found = 1;
            }
            else{
                  printf("Error! Please enter 'y' or 'n'.\n");
                fprintf(tempFile, "%d %s %s %d\n", client.idcl, client.name, client.add, client.phone);
            found=1;
            }
        }
        else{
        fprintf(tempFile, "%d %s %s %d\n", client.idcl, client.name, client.add, client.phone);
    }
    }
    if(!found){
            printf("Client not found:\n");
            printf("Please try again.\n");

        }
    fclose(filec);
    fclose(filec);
    fclose(tempFile);
    remove("clients.txt");
    rename("temp.txt", "clients.txt");
    filec = fopen("clients.txt", "a+");
}

void deleteClient(FILE *filec) {
    int id;
    char repon[3];
    printf("Enter Client ID to delete: ");
    scanf("%d", &id);

    FILE *tempFile = fopen("temp.txt", "w");
    if (tempFile == NULL) {
        printf("Failed to open temporary file.\n");
        return;
    }

    rewind(filec);
    int found = 0;
    Client client;
     while (fscanf(filec, "%d %s %s %d", &client.idcl, client.name, client.add, &client.phone) == 4) {
        if (client.idcl!= id) {
              fprintf(tempFile, "%d %s %s %d\n",client.idcl, client.name, client.add, client.phone);
        }else {
            found = 1;
        }
    }

    fclose(tempFile);
    fclose(filec);

    if (found) {
        printf("Client found. Do you want to delete this Client? (y/n):");
        scanf(" %s", repon);
        if (repon[0] == 'y') {
            if (remove("clients.txt")!= 0) {
                printf("Failed to delete original file.\n");
                return;
            }
            if (rename("temp.txt", "clients.txt")!= 0) {
                printf("Failed to rename temporary file.\n");
                return;
            }
            filec = fopen("clients.txt", "a+");
            if (filec == NULL) {
                printf("Failed to open file after deletion.\n");
                return;
            }
            printf("Client deleted successfully!\n");
            return;
        } else if (repon[0] == 'n') {
            // If user chooses 'n', restore the original file
            if (remove("temp.txt")!= 0) {
                printf("Failed to delete temporary file.\n");
                return;
            }
            filec = fopen("clients.txt", "r+");
            if (filec == NULL) {
                printf("Failed to open original file.\n");
                return;
            }
            printf("Client has not been deleted!\n");
            return;
        }
        else{
                if (remove("temp.txt")!= 0) {
                printf("Failed to delete temporary file.\n");
                return;
            }
            filec = fopen("clients.txt", "r+");
            if (filec == NULL) {
                printf("Failed to open original file.\n");
                return;
            }
            printf("Error! Please enter 'y' or 'n'.\n");
            return;

        }

    } else {
        if (remove("temp.txt")!= 0) {
            printf("Failed to delete temporary file.\n");
            return;
        }
        filec = fopen("clients.txt", "r+");
        if (filec == NULL) {
            printf("Failed to open original file.\n");
            return;
        }
        printf("Client not found.\n");
        return;
    }
}


//commande function

void addCommande(FILE *fileco) {
    Commande commande;
    printf("Enter commande details:\n");
    printf("Code: ");
    scanf("%d", &commande.code);

    // Check if the ID already exists in the file
    rewind(fileco); // Move file pointer to the beginning of the file
    int idExists = 0;
    int id;
    int clientid;
    int productid;
    int commandeqty;
    int price;
    int total;
    char comdate[15];
    while(fscanf(fileco, "%d %d %d %d %d %d %s", &id, &clientid, &productid, &commandeqty, &price, &total, comdate) == 7){
        if (id == commande.code) { // Check if the new ID already exists
            printf("Code already exists. Please enter a unique Code.\n");
            idExists = 1;
            break;
        }
    }

    if (idExists) {
        return;
    }

    printf("Client ID : ");
    scanf("%d", &commande.clientid);
    printf("Product ID : ");
    scanf("%d", &commande.productid);
    printf("Commande quatity : ");
    scanf("%d", &commande.commandeqty);
    printf("Price : ");
    scanf("%d", &commande.price);
    commande.total=commande.commandeqty*commande.price;
    printf("Total: %d \n",commande.total);
    printf("Commamde Date : ");
    scanf("%14s", commande.comdate);

    fprintf(fileco, "%d %d %d %d %d %d %s\n", commande.code, commande.clientid, commande.productid, commande.commandeqty, commande.price, commande.total, commande.comdate);
    printf("Commande added successfully!\n");



}

void displayCommandes(FILE *fileco) {
    Commande commande;
    int found=0;
    rewind(fileco);
    printf("Commande List:\n");
    while(fscanf(fileco, "%d %d %d %d %d %d %s", &commande.code, &commande.clientid, &commande.productid, &commande.commandeqty, &commande.price, &commande.total, commande.comdate) == 7){
    printf("----------------------------------------------------------------\n");
    printf("Code: %d, Client ID: %d, Product ID: %d, Quantity: %d, Price: %d, Total: %d, Date: %s\n",commande.code, commande.clientid, commande.productid, commande.commandeqty, commande.price, commande.total, commande.comdate );
    found=1;
    }
    if( !found) {
       printf("No Data\n");
    }
    else{
    printf("----------------------------------------------------------------\n");
    }
}
void searchCommande(FILE *fileco) {
    int id;
    printf("Enter Commande Code to search: ");
    scanf("%d", &id);

    Commande commande;
    rewind(fileco);
    while (fscanf(fileco, "%d %d %d %d %d %d %s", &commande.code, &commande.clientid, &commande.productid, &commande.commandeqty, &commande.price, &commande.total, commande.comdate) == 7){
        if (commande.code == id) {
            printf("Commande found!\n");
            printf("Code: %d, Client ID: %d, Product ID: %d, Quantity: %d, Price: %d, Total: %d, Date: %s\n",commande.code, commande.clientid, commande.productid, commande.commandeqty, commande.price, commande.total, commande.comdate );
            return;
        }
    }
    printf("Commande not found!\n");
}
void updateCommande(FILE *fileco) {
    int id;
    int found=0;
    printf("Enter Commande Code to update: ");
    scanf("%d", &id);

    Commande commande;
    FILE *tempFile = fopen("temp.txt", "w");
    rewind(fileco);
    while (fscanf(fileco, "%d %d %d %d %d %d %s", &commande.code, &commande.clientid, &commande.productid, &commande.commandeqty, &commande.price, &commande.total, commande.comdate) == 7){
        if (commande.code == id) {
            printf("Commande found. Do you want to update this Commande? (y/n):");
            char response[3];
            scanf(" %s", response);
            if (response[0] == 'y') {
            printf("Enter new commande details:\n");
            printf("Commande Code : ");
            scanf("%d", &commande.code);
            printf("Client ID : ");
            scanf("%d", &commande.clientid);
            printf("Product ID : ");
            scanf("%d", &commande.productid);
            printf("Commande quatity : ");
            scanf("%d", &commande.commandeqty);
            printf("Price : ");
            scanf("%d", &commande.price);
            commande.total=commande.commandeqty*commande.price;
            printf("Total: %d \n ",commande.total);
            printf("Commande Date : ");
            scanf("%14s", commande.comdate);
            printf("commande updated successfully!\n");
            fprintf(tempFile, "%d %d %d %d %d %d %s\n",commande.code, commande.clientid, commande.productid, commande.commandeqty, commande.price, commande.total, commande.comdate);
            found=1;
            }
            else if(response[0] == 'n'){
                    printf("Commande has not been update!\n");
                    fprintf(tempFile, "%d %d %d %d %d %d %s\n",commande.code, commande.clientid, commande.productid, commande.commandeqty, commande.price, commande.total, commande.comdate);
                found = 1;
            }
            else{
                  printf("Error! Please enter 'y' or 'n'.\n");
                  fprintf(tempFile, "%d %d %d %d %d %d %s\n",commande.code, commande.clientid, commande.productid, commande.commandeqty, commande.price, commande.total, commande.comdate);
            found=1;
            }
        }
        else{
        fprintf(tempFile, "%d %d %d %d %d %d %s\n",commande.code, commande.clientid, commande.productid, commande.commandeqty, commande.price, commande.total, commande.comdate);
    }
    }
    if(!found){
            printf("Commande not found:\n");
            printf("Please try again.\n");

        }

    fclose(fileco);
    fclose(tempFile);
    remove("commandes.txt");
    rename("temp.txt", "commandes.txt");
    fileco = fopen("commandes.txt", "a+");
}

void deleteCommande(FILE *fileco) {
    int id;
    char repon[3];
    printf("Enter Commande Code to delete: ");
    scanf("%d", &id);

    FILE *tempFile = fopen("temp.txt", "w");
    if (tempFile == NULL) {
        printf("Failed to open temporary file.\n");
        return;
    }

    rewind(fileco);
    int found = 0;
    Commande commande;
      while (fscanf(fileco, "%d %d %d %d %d %d %s", &commande.code, &commande.clientid, &commande.productid, &commande.commandeqty, &commande.price, &commande.total, commande.comdate) == 7){
        if (commande.code!= id) {
            fprintf(tempFile, "%d %d %d %d %d %d %s\n",commande.code, commande.clientid, commande.productid, commande.commandeqty, commande.price, commande.total, commande.comdate);
        } else {
            found = 1;
        }
    }

    fclose(tempFile);
    fclose(fileco);

    if (found) {
        printf("Commande found. Do you want to delete this Commande? (y/n):");
        scanf(" %s", repon);
        if (repon[0] == 'y') {
            if (remove("commandes.txt")!= 0) {
                printf("Failed to delete original file.\n");
                return;
            }
            if (rename("temp.txt", "commandes.txt")!= 0) {
                printf("Failed to rename temporary file.\n");
                return;
            }
            fileco = fopen("commandes.txt", "a+");
            if (fileco == NULL) {
                printf("Failed to open file after deletion.\n");
                return;
            }
            printf("Commande deleted successfully!\n");
            return;
        } else if (repon[0] == 'n') {
            // If user chooses 'n', restore the original file
            if (remove("temp.txt")!= 0) {
                printf("Failed to delete temporary file.\n");
                return;
            }
            fileco = fopen("commandes.txt", "r+");
            if (fileco == NULL) {
                printf("Failed to open original file.\n");
                return;
            }
            printf("Commande has not been deleted!\n");
            return;
        }
        else{
                if (remove("temp.txt")!= 0) {
                printf("Failed to delete temporary file.\n");
                return;
            }
            fileco = fopen("commandes.txt", "r+");
            if (fileco == NULL) {
                printf("Failed to open original file.\n");
                return;
            }
            printf("Error! Please enter 'y' or 'n'.\n");
            return;

        }
    } else {
        if (remove("temp.txt")!= 0) {
            printf("Failed to delete temporary file.\n");
            return;
        }
        fileco = fopen("commandes.txt", "r+");
        if (fileco == NULL) {
            printf("Failed to open original file.\n");
            return;
        }
        printf("Commande not found.\n");
        return;
    }
}

//product function

void addProduct(FILE *filep) {
    Product product;
    printf("Enter product details:\n");
    printf("Code: ");
    scanf("%d", &product.code);
    // Check if the ID already exists in the file
    rewind(filep); // Move file pointer to the beginning of the file
    int idExists = 0;
    int id;
    char name[50];
    int proqty;
    float price;
    char expdate[15];
     while (fscanf(filep, "%d %s %d %f %s", &id, name, &proqty , &price, expdate) == 5) {
        if (id == product.code) { // Check if the new ID already exists
            printf("Code already exists. Please enter a unique Code.\n");
            idExists = 1;
            break;
        }
    }

    if (idExists) {
        return;
    }

    printf("Name: ");
    scanf("%s", product.name);
    printf("Quantity: ");
    scanf("%d", &product.proqty);
    printf("Price: ");
    scanf("%f", &product.price);
    printf("Expiration Date: ");
    scanf("%s", &product.expdate);

    fprintf(filep, "%d %s %d %.2f %s\n", product.code, product.name, product.proqty, product.price, product.expdate);
    printf("Product added successfully!\n");

}

void displayProducts(FILE *filep) {
    Product product;
    int found=0;
    rewind(filep);
    printf("Product List:\n");
    while (fscanf(filep, "%d %s %d %f %s", &product.code, product.name, &product.proqty , &product.price, product.expdate) == 5) {
    printf("----------------------------------------------------------------\n");
    printf("Code: %d, Name: %s, Quantity: %d, Price: %.2f, Expiration Date: %s\n", product.code, product.name, product.proqty, product.price, product.expdate);
    found=1;
    }
    if(!found) {
       printf("No Data\n");
    }
    else{
    printf("----------------------------------------------------------------\n");
    }
}

void searchProduct(FILE *filep) {
    int id;
    printf("Enter product code to search: ");
    scanf("%d", &id);

    Product product;
    rewind(filep);
   while (fscanf(filep, "%d %s %d %f %s", &product.code, product.name, &product.proqty , &product.price, product.expdate) == 5) {
        if (product.code == id) {
            printf("Product found!\n");
            printf("Code: %d, Name: %s, Quantity: %d, Price: %.2f, Expiration Date: %s\n", product.code, product.name, product.proqty, product.price, product.expdate);
            return;
        }
    }
    printf("Product not found!\n");
}
void updateProduct(FILE *filep) {
    int id;
    int found=0;
    printf("Enter product Code to update: ");
    scanf("%d", &id);

    Product product;
    FILE *tempFile = fopen("temp.txt", "w");
    rewind(filep);
     while (fscanf(filep, "%d %s %d %f %s", &product.code, product.name, &product.proqty , &product.price, product.expdate) == 5) {
        if (product.code == id) {
            printf("product found. Do you want to update this product? (y/n):");
            char response[3];
            scanf(" %s", response);
            if (response[0] == 'y') {
            printf("Enter new product details:\n");
            printf("product Code: ");
            scanf("%d", &product.code);
            printf("Name: ");
            scanf("%20s", product.name);
            printf("Quantity: ");
            scanf("%d", &product.proqty);
            printf("Price: ");
            scanf("%f", &product.price);
            printf("Expiration Date: ");
            scanf("%20s", &product.expdate);
            printf("Product updated successfully!\n");
            fprintf(tempFile, "%d %s %d %.2f %s\n", product.code, product.name, product.proqty, product.price, product.expdate);
            found=1;
            }
            else if(response[0] == 'n'){
                    printf("Product has not been update!\n");
                    fprintf(tempFile, "%d %s %d %.2f %s\n", product.code, product.name, product.proqty, product.price, product.expdate);
                found = 1;
            }
            else{
                  printf("Error! Please enter 'y' or 'n'.\n");
                  fprintf(tempFile, "%d %s %d %.2f %s\n", product.code, product.name, product.proqty, product.price, product.expdate);
            found=1;
            }
        }
        else{
         fprintf(tempFile, "%d %s %d %.2f %s\n", product.code, product.name, product.proqty, product.price, product.expdate);
    }
    }
    if(!found){
            printf("Product not found:\n");
            printf("Please try again.\n");

        }

    fclose(filep);
    fclose(tempFile);
    remove("products.txt");
    rename("temp.txt", "products.txt");
    filep = fopen("products.txt", "a+");
}

void deleteProduct(FILE *filep) {
    int id;
    char repon[3];
    printf("Enter product Code to delete: ");
    scanf("%d", &id);

    FILE *tempFile = fopen("temp.txt", "w");
    if (tempFile == NULL) {
        printf("Failed to open temporary file.\n");
        return;
    }

    rewind(filep);
    int found = 0;

    Product product;
    while (fscanf(filep, "%d %s %d %f %s", &product.code, product.name, &product.proqty , &product.price, product.expdate) == 5) {
        if (product.code!= id) {
            fprintf(tempFile, "%d %s %d %.2f %s\n", product.code, product.name, product.proqty, product.price, product.expdate);
        } else {
            found = 1;
        }
    }

    fclose(tempFile);
    fclose(filep);

    if (found) {
        printf("Product found. Do you want to delete this Product? (y/n):");
        scanf(" %s", repon);
        if (repon[0] == 'y') {
            if (remove("products.txt")!= 0) {
                printf("Failed to delete original file.\n");
                return;
            }
            if (rename("temp.txt", "products.txt")!= 0) {
                printf("Failed to rename temporary file.\n");
                return;
            }
            filep = fopen("products.txt", "a+");
            if (filep == NULL) {
                printf("Failed to open file after deletion.\n");
                return;
            }
            printf("Product deleted successfully!\n");
            return;
        } else if (repon[0] == 'n') {
            // If user chooses 'n', restore the original file
            if (remove("temp.txt")!= 0) {
                printf("Failed to delete temporary file.\n");
                return;
            }
            filep = fopen("products.txt", "r+");
            if (filep == NULL) {
                printf("Failed to open original file.\n");
                return;
            }
            printf("Product has not been deleted!\n");
            return;
        }
        else{
                if (remove("temp.txt")!= 0) {
                printf("Failed to delete temporary file.\n");
                return;
            }
            filep = fopen("products.txt", "r+");
            if (filep == NULL) {
                printf("Failed to open original file.\n");
                return;
            }
            printf("Error! Please enter 'y' or 'n'.\n");
            return;

        }
    } else {
        if (remove("temp.txt")!= 0) {
            printf("Failed to delete temporary file.\n");
            return;
        }
        filep = fopen("products.txt", "r+");
        if (filep == NULL) {
            printf("Failed to open original file.\n");
            return;
        }
        printf("Product not found.\n");
        return;
    }
}



// Bill function

void addBill(FILE *fileb) {
    Bill bill;
    printf("Enter Bill details:\n");
    printf("Code: ");
    scanf("%d", &bill.code);
    // Check if the ID already exists in the file
    rewind(fileb); // Move file pointer to the beginning of the file
    int idExists = 0;
    int id;
    int suppid;
    int productid;
    int qty;
    float price;
    float total;
    char billdate[15];
    while (fscanf(fileb, "%d %d %d %d %f %f %s", &id, &suppid, &productid, &qty, &price, &total, billdate) == 7) {
        if (id == bill.code) { // Check if the new ID already exists
            printf("Code already exists. Please enter a unique Code.\n");
            idExists = 1;
            break;
        }
    }

    if (idExists) {
        return;
    }
    printf("Supplier ID : ");
    scanf("%d", &bill.suppid);
    printf("Product ID : ");
    scanf("%d", &bill.productid);
    printf("Product Quantity : ");
    scanf("%d", &bill.qty);
    printf("Price : ");
    scanf("%f", &bill.price);
    bill.total =bill.qty * bill.price;
    printf("Total : %.2f\n",bill.total);
   // scanf("%f", &bill.total);
    printf("Bill Date : ");
    scanf("%14s", &bill.billdate);

    fprintf(fileb, "%d %d %d %d %.2f %.2f %s\n", bill.code, bill.suppid, bill.productid, bill.qty, bill.price, bill.total, bill.billdate);
    printf("Bill added successfully!\n");

}

void displayBills(FILE *fileb) {
    Bill bill;
    int found=0;
    rewind(fileb);
    printf("Bill List:\n");
    while (fscanf(fileb, "%d %d %d %d %f %f %s", &bill.code, &bill.suppid, &bill.productid, &bill.qty, &bill.price, &bill.total, bill.billdate) == 7) {
        printf("----------------------------------------------------------------\n");
        printf("Code: %d, Supplier ID: %d, Product ID: %d, Product Quantity: %d, Price: %.2f, Total: %.2f, Bill Date: %s\n", bill.code, bill.suppid, bill.productid, bill.qty, bill.price, bill.total, bill.billdate);
        found=1;
    }
    if( !found) {
       printf("No Data\n");
    }
    else{
    printf("----------------------------------------------------------------\n");
    }
}

void searchBill(FILE *fileb) {
    int id;
    printf("Enter Bill Code to search: ");
    scanf("%d", &id);

    Bill bill;
    rewind(fileb);
    while (fscanf(fileb, "%d %d %d %d %f %f %s", &bill.code, &bill.suppid, &bill.productid, &bill.qty, &bill.price, &bill.total, bill.billdate) == 7) {
        if (bill.code == id) {
            printf("Bill found!\n");
            printf("Code: %d, Supplier ID: %d, Product ID: %d, Product Quantity: %d, Price: %.2f, Total: %.2f, Bill Date: %s\n", bill.code, bill.suppid, bill.productid, bill.qty, bill.price, bill.total, bill.billdate);
            return;
        }
    }
    printf("Bill not found!\n");
}
void updateBill(FILE *fileb) {
    int id;
    int found=0;
    printf("Enter Bill Code to update: ");
    scanf("%d", &id);

    Bill bill;
    FILE *tempFile = fopen("temp.txt", "w");
    rewind(fileb);
    while (fscanf(fileb, "%d %d %d %d %f %f %s", &bill.code, &bill.suppid, &bill.productid, &bill.qty, &bill.price, &bill.total, bill.billdate) == 7) {
        if (bill.code == id){
            printf("Bill found. Do you want to update this Bill? (y/n):");
            char response[3];
            scanf(" %s", response);
            if (response[0] == 'y') {
            printf("Enter new Bill details:\n");
            printf("Bill Code : ");
            scanf("%d", &bill.code);
            printf("Supplier ID : ");
            scanf("%d", &bill.suppid);
            printf("Product ID : ");
            scanf("%d", &bill.productid);
            printf("Product Quantity : ");
            scanf("%d", &bill.qty);
            printf("Price : ");
            scanf("%f", &bill.price);
            bill.total =bill.qty * bill.price;
            printf("Total : %.2f\n",bill.total);
           // scanf("%f", &bill.total);
            printf("Bill Date : ");
            scanf("%s", &bill.billdate);
            printf("Bill updated successfully!\n");
            fprintf(tempFile, "%d %d %d %d %.2f %.2f %s\n", bill.code, bill.suppid, bill.productid, bill.qty, bill.price, bill.total, bill.billdate);
            found=1;
            }
            else if(response[0] == 'n'){
                    printf("Bill has not been update!\n");
                     fprintf(tempFile, "%d %d %d %d %.2f %.2f %s\n", bill.code, bill.suppid, bill.productid, bill.qty, bill.price, bill.total, bill.billdate);
            found=1;
            }
            else{
                  printf("Error! Please enter 'y' or 'n'.\n");
                   fprintf(tempFile, "%d %d %d %d %.2f %.2f %s\n", bill.code, bill.suppid, bill.productid, bill.qty, bill.price, bill.total, bill.billdate);
            found=1;
            }
        }
        else{
          fprintf(tempFile, "%d %d %d %d %.2f %.2f %s\n", bill.code, bill.suppid, bill.productid, bill.qty, bill.price, bill.total, bill.billdate);
    }
    }
    if(!found){
            printf("Bill not found:\n");
            printf("Please try again.\n");

        }

    fclose(fileb);
    fclose(tempFile);
    remove("bills.txt");
    rename("temp.txt", "bills.txt");
    fileb = fopen("bills.txt", "a+");
}

void deleteBill(FILE *fileb) {
    int id;
    char repon[3];
    printf("Enter Bill Code to delete: ");
    scanf("%d", &id);

    FILE *tempFile = fopen("temp.txt", "w");
    if (tempFile == NULL) {
        printf("Failed to open temporary file.\n");
        return;
    }

    rewind(fileb);
    int found = 0;

    Bill bill;
    while (fscanf(fileb, "%d %d %d %d %f %f %s", &bill.code, &bill.suppid, &bill.productid, &bill.qty, &bill.price, &bill.total, bill.billdate) == 7) {
        if (bill.code!= id) {
            fprintf(tempFile, "%d %d %d %d %.2f %.2f %s\n", bill.code, bill.suppid, bill.productid, bill.qty, bill.price, bill.total, bill.billdate);
        } else {
            found = 1;
        }
    }

    fclose(tempFile);
    fclose(fileb);

    if (found) {
        printf("Bill found. Do you want to delete this Bill? (y/n):");
        scanf(" %s", repon);
        if (repon[0] == 'y') {
            if (remove("bills.txt")!= 0) {
                printf("Failed to delete original file.\n");
                return;
            }
            if (rename("temp.txt", "bills.txt")!= 0) {
                printf("Failed to rename temporary file.\n");
                return;
            }
            fileb = fopen("bills.txt", "a+");
            if (fileb == NULL) {
                printf("Failed to open file after deletion.\n");
                return;
            }
            printf("Bill deleted successfully!\n");
            return;
        } else if (repon[0] == 'n') {
            // If user chooses 'n', restore the original file
            if (remove("temp.txt")!= 0) {
                printf("Failed to delete temporary file.\n");
                return;
            }
            fileb = fopen("bills.txt", "r+");
            if (fileb == NULL) {
                printf("Failed to open original file.\n");
                return;
            }
            printf("Bill has not been deleted!\n");
            return;
        }
        else{
                if (remove("temp.txt")!= 0) {
                printf("Failed to delete temporary file.\n");
                return;
            }
            fileb = fopen("bills.txt", "r+");
            if (fileb == NULL) {
                printf("Failed to open original file.\n");
                return;
            }
            printf("Error! Please enter 'y' or 'n'.\n");
            return;

        }
    } else {
        if (remove("temp.txt")!= 0) {
            printf("Failed to delete temporary file.\n");
            return;
        }
        fileb = fopen("bills.txt", "r+");
        if (fileb == NULL) {
            printf("Failed to open original file.\n");
            return;
        }
        printf("Bill not found.\n");
        return;
    }
}

//supplier function

void addSupplier(FILE *files) {
    Supplier supplier;
    printf("Enter Supplier details:\n");
    printf("Supplier ID: ");
    scanf("%d", &supplier.supplierid);
    // Check if the ID already exists in the file
    rewind(files); // Move file pointer to the beginning of the file
    int idExists = 0;
    int id;
    char name[50];
    char add[100];
    int phone;
    while (fscanf(files, "%d %s %s %d", &id, name, add, &phone) == 4) {
        if (id == supplier.supplierid) { // Check if the new ID already exists
            printf("Supplier ID already exists. Please enter a unique Supplier ID.\n");
            idExists = 1;
            break;
        }
    }

    if (idExists) {
        return;
    }
    printf("Name: ");
    scanf("%s", supplier.name);
    printf("Address: ");
    scanf("%s", supplier.add);
    printf("Phone: ");
    scanf("%d", &supplier.phone);

    fprintf(files, "%d %s %s %d\n", supplier.supplierid, supplier.name, supplier.add, supplier.phone);
    printf("Supplier added successfully!\n");

}


void displaySuppliers(FILE *files) {
    Supplier supplier;
    int found=0;
    rewind(files);
    printf("Supplier List:\n");

    while (fscanf(files, "%d %s %s %d", &supplier.supplierid, supplier.name, supplier.add, &supplier.phone) == 4) {
        printf("----------------------------------------------------------------\n");
        printf("Supplier ID: %d, Name: %s, Address: %s, Phone: %d\n", supplier.supplierid, supplier.name, supplier.add, supplier.phone);
        found=1;
    }
    if( !found) {
       printf("No Data\n");
    }
    else{
    printf("----------------------------------------------------------------\n");
    }
}

void searchSupplier(FILE *files) {
    int id;
    printf("Enter Supplier ID to search: ");
    scanf("%d", &id);

    Supplier supplier;
    rewind(files);
    while (fscanf(files, "%d %s %s %d", &supplier.supplierid, supplier.name, supplier.add, &supplier.phone) == 4) {
        if (supplier.supplierid == id) {
            printf("Supplier found!\n");
            printf("Supplier ID: %d, Name: %s, Address: %s, Phone: %d\n", supplier.supplierid, supplier.name, supplier.add, supplier.phone);
            return;
        }
    }
    printf("Supplier not found!\n");
}
void updateSupplier(FILE *files) {
    int id;
    int  found=0;
    printf("Enter Supplier ID to update: ");
    scanf("%d", &id);

    Supplier supplier;
    FILE *tempFile = fopen("temp.txt", "w");
    rewind(files);
    while (fscanf(files, "%d %s %s %d", &supplier.supplierid, supplier.name, supplier.add, &supplier.phone) == 4) {
        if (supplier.supplierid == id){
            printf("Supplier found. Do you want to update this Supplier? (y/n):");
            char response[3];
            scanf(" %s", response);
            if (response[0] == 'y') {
             printf("Enter new supplier details:\n");
             printf("Supplier ID : ");
             scanf("%d", &supplier.supplierid);
             printf("Name: ");
             scanf("%s", supplier.name);
             printf("Address: ");
             scanf("%s", supplier.add);
             printf("Phone: ");
             scanf("%d", &supplier.phone);
             printf("Supplier updated successfully!\n");
             fprintf(tempFile, "%d %s %s %d\n", supplier.supplierid, supplier.name, supplier.add, supplier.phone);
             found=1;
            }
            else if(response[0] == 'n'){
                    printf("Supplier has not been update!\n");
                      fprintf(tempFile, "%d %s %s %d\n", supplier.supplierid, supplier.name, supplier.add, supplier.phone);
             found=1;
            }
            else{
                  printf("Error! Please enter 'y' or 'n'.\n");
                   fprintf(tempFile, "%d %s %s %d\n", supplier.supplierid, supplier.name, supplier.add, supplier.phone);
             found=1;
            }
        }
        else{
           fprintf(tempFile, "%d %s %s %d\n", supplier.supplierid, supplier.name, supplier.add, supplier.phone);
    }
    }
    if(!found){
            printf("Supplier not found:\n");
            printf("Please try again.\n");

        }


    fclose(files);
    fclose(tempFile);
    remove("suppliers.txt");
    rename("temp.txt", "suppliers.txt");
    files = fopen("suppliers.txt", "a+");
}

void deleteSupplier(FILE *files) {
    int id;
    char repon[3];
    printf("Enter Supplier ID to delete: ");
    scanf("%d", &id);

    FILE *tempFile = fopen("temp.txt", "w");
    if (tempFile == NULL) {
        printf("Failed to open temporary file.\n");
        return;
    }

    rewind(files);
    int found = 0;

    Supplier supplier;
    while (fscanf(files, "%d %s %s %d", &supplier.supplierid, supplier.name, supplier.add, &supplier.phone) == 4) {
        if (supplier.supplierid!= id) {
            fprintf(tempFile, "%d %s %s %d\n", supplier.supplierid, supplier.name, supplier.add, supplier.phone);
        } else {
            found = 1;
        }
    }

    fclose(tempFile);
    fclose(files);

    if (found) {
        printf("Supplier found. Do you want to delete this Supplier? (y/n):");
        scanf(" %s", repon);
        if (repon[0] == 'y') {
            if (remove("suppliers.txt")!= 0) {
                printf("Failed to delete original file.\n");
                return;
            }
            if (rename("temp.txt", "suppliers.txt")!= 0) {
                printf("Failed to rename temporary file.\n");
                return;
            }
            files = fopen("suppliers.txt", "a+");
            if (files == NULL) {
                printf("Failed to open file after deletion.\n");
                return;
            }
            printf("Supplier deleted successfully!\n");
            return;
        } else if (repon[0] == 'n') {
            // If user chooses 'n', restore the original file
            if (remove("temp.txt")!= 0) {
                printf("Failed to delete temporary file.\n");
                return;
            }
            files = fopen("suppliers.txt", "r+");
            if (files == NULL) {
                printf("Failed to open original file.\n");
                return;
            }
            printf("Supplier has not been deleted!\n");
            return;
        }
        else{
                if (remove("temp.txt")!= 0) {
                printf("Failed to delete temporary file.\n");
                return;
            }
            files = fopen("suppliers.txt", "r+");
            if (files == NULL) {
                printf("Failed to open original file.\n");
                return;
            }
            printf("Error! Please enter 'y' or 'n'.\n");
            return;

        }
    } else {
        if (remove("temp.txt")!= 0) {
            printf("Failed to delete temporary file.\n");
            return;
        }
        files = fopen("suppliers.txt", "r+");
        if (files == NULL) {
            printf("Failed to open original file.\n");
            return;
        }
        printf("Supplier not found.\n");
        return;
    }
}

void displayMainMenu() {
    printf("\t\t\t\t\t -----------------------------------\n");
    printf("\n");
    printf("\t\t\t\t\t *Drug Inventory Management System*:\n");
    printf("\n");
    printf("\t\t\t\t\t -----------------------------------\n");

    printf("\t\t\t\t\t  1. >Clients Management Side--> \n");
    printf("\t\t\t\t\t  2. >Commandes Management Side-->\n");
    printf("\t\t\t\t\t  3. >Products Management Side-->\n");
    printf("\t\t\t\t\t  4. >Bills Management Side-->\n");
    printf("\t\t\t\t\t  5. >Suppliers Management Side-->\n");
    printf("\t\t\t\t\t  6. >Exit.\n");
    printf("\t\t\t\t\t-------------------------------------\n");
    printf("Enter your choice: ");
}

void displayClientsMenu(FILE *filec) {
    printf("\t\t\t\t\t --------------------------\n");
    printf("\n");
    printf("\t\t\t\t\t *Clients Management Side*:\n");
    printf("\n");
    printf("\t\t\t\t\t --------------------------\n");

    printf("\t\t\t\t\t  1. Add Client\n");
    printf("\t\t\t\t\t  2. Display Clients\n");
    printf("\t\t\t\t\t  3. Search Client\n");
    printf("\t\t\t\t\t  4. Update Client\n");
    printf("\t\t\t\t\t  5. Delete Client\n");
    printf("\t\t\t\t\t  6. Exit\n");
    printf("\t\t\t\t\t  7. Return to Main Menu\n");
    printf("\t\t\t\t\t --------------------------\n");
    printf("Enter your choice: ");
}

void displayCommandesMenu(FILE *fileco) {
    printf("\t\t\t\t\t ----------------------------\n");
    printf("\n");
    printf("\t\t\t\t\t *Commandes Management Side*:\n");
    printf("\n");
    printf("\t\t\t\t\t ----------------------------\n");

    printf("\t\t\t\t\t  1. Add Commande\n");
    printf("\t\t\t\t\t  2. Display Commandes\n");
    printf("\t\t\t\t\t  3. Search Commande\n");
    printf("\t\t\t\t\t  4. Update Commande\n");
    printf("\t\t\t\t\t  5. Delete Commande\n");
    printf("\t\t\t\t\t  6. Exit\n");
    printf("\t\t\t\t\t  7. Return to Main Menu\n");
    printf("\t\t\t\t\t ----------------------------\n");
    printf("Enter your choice: ");
}

void displayProductsMenu(FILE *filep) {
    printf("\t\t\t\t\t ---------------------------\n");
    printf("\n");
    printf("\t\t\t\t\t *Products Management Side*:\n");
    printf("\n");
    printf("\t\t\t\t\t ---------------------------\n");

    printf("\t\t\t\t\t  1. Add Product\n");
    printf("\t\t\t\t\t  2. Display Products\n");
    printf("\t\t\t\t\t  3. Search Product\n");
    printf("\t\t\t\t\t  4. Update Product\n");
    printf("\t\t\t\t\t  5. Delete Product\n");
    printf("\t\t\t\t\t  6. Exit\n");
    printf("\t\t\t\t\t  7. Return to Main Menu\n");
    printf("\t\t\t\t\t ---------------------------\n");
    printf("Enter your choice: ");
}

void displayBillsMenu(FILE *fileb) {
    printf("\t\t\t\t\t ---------------------------\n");
    printf("\n");
    printf("\t\t\t\t\t *Bills Management Side*:   \n");
    printf("\n");
    printf("\t\t\t\t\t ---------------------------\n");

    printf("\t\t\t\t\t  1. Add Bill\n");
    printf("\t\t\t\t\t  2. Display Bills\n");
    printf("\t\t\t\t\t  3. Search Bill\n");
    printf("\t\t\t\t\t  4. Update Bill\n");
    printf("\t\t\t\t\t  5. Delete Bill\n");
    printf("\t\t\t\t\t  6. Exit\n");
    printf("\t\t\t\t\t  7. Return to Main Menu\n");
    printf("\t\t\t\t\t ---------------------------\n");
    printf("Enter your choice: ");
}

void displaySuppliersMenu(FILE *files) {
    printf("\t\t\t\t\t ---------------------------\n");
    printf("\n");
    printf("\t\t\t\t\t *Suppliers Management Side*:\n");
    printf("\n");
    printf("\t\t\t\t\t ---------------------------\n");

    printf("\t\t\t\t\t  1. Add Supplier\n");
    printf("\t\t\t\t\t  2. Display Suppliers\n");
    printf("\t\t\t\t\t  3. Search Supplier\n");
    printf("\t\t\t\t\t  4. Update Supplier\n");
    printf("\t\t\t\t\t  5. Delete Supplier\n");
    printf("\t\t\t\t\t  6. Exit\n");
    printf("\t\t\t\t\t  7. Return to Main Menu\n");
    printf("\t\t\t\t\t ---------------------------\n");
    printf("Enter your choice: ");
}


void returnMain() {
int choice;
int choicec;
int choiceco;
int choicep;
int choiceb;
int choices;
    FILE *filec = fopen("clients.txt", "a+");
    if (filec == NULL) {
        printf("Error opening file!\n");
        return;
    }
    FILE *fileco = fopen("commandes.txt", "a+");
    if (fileco == NULL) {
        printf("Error opening file!\n");
        return;
    }
    FILE *filep = fopen("products.txt", "a+");
    if (filep == NULL) {
        printf("Error opening file!\n");
        return;
    }
    FILE *fileb = fopen("bills.txt", "a+");
    if (fileb == NULL) {
        printf("Error opening file!\n");
        return;
    }
    FILE *files = fopen("suppliers.txt", "a+");
    if (files == NULL) {
        printf("Error opening file!\n");
        return;
    }
    do {
        displayMainMenu();
        scanf("%d", &choice);
        //printf("--------------------------------------\n");
          system("cls");

        switch (choice) {
            case 1: {
                int choicec;
                while (1) {
                    displayClientsMenu(filec);
                    scanf("%d", &choicec);
                    //printf("------------------------------\n");
                      system("cls");

                    switch (choicec) {
                        case 1:
                            addClient(filec);
                            break;
                        case 2:
                            displayClients(filec);
                            break;
                        case 3:
                            searchClient(filec);
                            break;
                        case 4:
                            updateClient(filec);
                            break;
                        case 5:
                            deleteClient(filec);
                            break;
                        case 6:
                            fclose(filec);
                             printf("G O O D   L U C K!\n");
                            return;
                        case 7:
                            returnMain();
                            return;
                        default:
                            printf("Invalid choice!\n");
                    }
                }
                break;
            }
            case 2: {
                int choiceco;
                while (1) {
                    displayCommandesMenu(fileco);
                    scanf("%d", &choiceco);
                    printf("------------------------------\n");
                      system("cls");

                    switch (choiceco) {
                        case 1:
                            addCommande(fileco);
                            break;
                        case 2:
                            displayCommandes(fileco);
                            break;
                        case 3:
                            searchCommande(fileco);
                            break;
                        case 4:
                            updateCommande(fileco);
                            break;
                        case 5:
                            deleteCommande(fileco);
                            break;
                        case 6:
                            fclose(fileco);
                             printf("G O O D   L U C K!\n");
                            return;
                        case 7:
                            returnMain();
                            return;
                        default:
                            printf("Invalid choice!\n");
                    }
                }
                break;
            }
            case 3: {
                int choicep;
                while (1) {
                    displayProductsMenu(filep);
                    scanf("%d", &choicep);
                    printf("------------------------------\n");
                      system("cls");

                    switch (choicep) {
                        case 1:
                            addProduct(filep);
                            break;
                        case 2:
                            displayProducts(filep);
                            break;
                        case 3:
                            searchProduct(filep);
                            break;
                        case 4:
                            updateProduct(filep);
                            break;
                        case 5:
                            deleteProduct(filep);
                            break;
                        case 6:
                            fclose(filep);
                             printf("G O O D   L U C K!\n");
                            return;
                        case 7:
                            returnMain();
                            return;
                        default:
                            printf("Invalid choice!\n");
                    }
                }
                break;
            }
            case 4: {
                int choiceb;
                while (1) {
                    displayBillsMenu(fileb);
                    scanf("%d", &choiceb);
                    printf("------------------------------\n");
                      system("cls");

                    switch (choiceb) {
                        case 1:
                            addBill(fileb);
                            break;
                        case 2:
                            displayBills(fileb);
                            break;
                        case 3:
                            searchBill(fileb);
                            break;
                        case 4:
                            updateBill(fileb);
                            break;
                        case 5:
                            deleteBill(fileb);
                            break;
                        case 6:
                            fclose(fileb);
                             printf("G O O D   L U C K!\n");
                            return;
                        case 7:
                            returnMain();
                            return;
                        default:
                            printf("Invalid choice!\n");
                    }
                }
                break;
            }
            case 5: {
                int choices;
                while (1) {
                    displaySuppliersMenu(files);
                    scanf("%d", &choices);
                    printf("------------------------------\n");
                      system("cls");
                    switch (choices) {
                        case 1:
                            addSupplier(files);
                            break;
                        case 2:
                            displaySuppliers(files);
                            break;
                        case 3:
                            searchSupplier(files);
                            break;
                        case 4:
                            updateSupplier(files);
                            break;
                        case 5:
                            deleteSupplier(files);
                            break;
                        case 6:
                            fclose(files);
                             printf("G O O D   L U C K!\n");
                            return;
                        case 7:
                             fclose(filec);
                             fclose(fileco);
                             fclose(filep);
                             fclose(fileb);
                             fclose(files);
                            returnMain();
                            return;
                        default:
                            printf("Invalid choice!\n");
                    }
                }
                break;
            }
            case 6:
                fclose(filec);
                fclose(fileco);
                fclose(filep);
                fclose(fileb);
                fclose(files);
                 printf("G O O D   L U C K!\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }

    } while (choice!= 6);
}

int main() {
    FILE *filec = fopen("clients.txt", "a+");
    if (filec == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    FILE *fileco = fopen("commandes.txt", "a+");
    if (fileco == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    FILE *filep = fopen("products.txt", "a+");
    if (filep == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    FILE *fileb = fopen("bills.txt", "a+");
    if (fileb == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
    FILE *files = fopen("suppliers.txt", "a+");
    if (files == NULL) {
        printf("Error opening file!\n");
        return 1;
    }
int j;
    int choice;
int choicec;
int choiceco;
int choicep;
int choiceb;
int choices;
int choicel;
    char username[] = "admin";
    char password[] = "12345";

    char input_username[20];
    char input_password[20];

    printf("\t\t\t\t\t ---------------------------------------------\n");
    printf("\n");
    printf("\t\t\t\t\t*Welcome To Drug Inventory Management System*\n");
    printf("\n");
    printf("\t\t\t\t\t ---------------------------------------------\n");
    printf("\n");


 // do{

    printf("\t\t\t\t\t\t---------------------------\n");
    printf("\n");
    printf("\t\t\t\t\t\t    *Login To System*:\n");
    printf("\n");
    printf("\t\t\t\t\t\t----------------------------\n");

    printf("\t\t\t\t\t\t  1.login        2.Exit\n");
    printf("\t\t\t\t\t\t----------------------------\n");
    printf("Enter your choice: ");
   // printf("\t\t\t\t\t  2. Display Clients\n");
    scanf("%d",&choicel);
    printf("\n");
        //printf("--------------------------------------\n");
          //system("cls");
switch(choicel){
    case 1:{

    printf("Enter Username :--> ");
    scanf("%s",input_username);
    //fgets(input_username, 20, stdin);
   //input_username[strcspn(input_username, "\n")] = 0; // Remove newline character

 //printf("\n");
    printf("Enter Password :--> ");
    int i;
    for (i = 0; i < 20; i++) {
        input_password[i] = getch();
        if (input_password[i] == 13) break; // Check for Enter key press
        printf("*");
    }
    input_password[i] = '\0'; // Null-terminate the password string

    printf("\n");
 system("cls");


  if (strcmp(username, input_username) == 0 && strcmp(password, input_password) == 0) {
    //printf("\n");
    printf("\t\t\t\t\t -------------------\n");
    printf("\t\t\t\t\t *Login Successful!*\n");
    printf("\t\t\t\t\t -------------------\n");
    printf("\n");
    printf("\n");



      do {
        displayMainMenu();
        scanf("%d", &choice);
        //printf("--------------------------------------\n");
          system("cls");

        switch (choice) {
            case 1: {
                int choicec;
                while (1) {
                    displayClientsMenu(filec);
                    scanf("%d", &choicec);
                    //printf("------------------------------\n");
                      system("cls");

                    switch (choicec) {
                        case 1:
                            addClient(filec);
                            break;
                        case 2:
                            displayClients(filec);
                            break;
                        case 3:
                            searchClient(filec);
                            break;
                        case 4:
                            updateClient(filec);
                            break;
                        case 5:
                            deleteClient(filec);
                            break;
                        case 6:
                            fclose(filec);
                             printf("G O O D   L U C K!\n");
                            return;
                        case 7:
                            fclose(filec);
                             fclose(fileco);
                             fclose(filep);
                             fclose(fileb);
                             fclose(files);
                            returnMain();
                            return;
                        default:
                            printf("Invalid choice!\n");
                    }
                }
                break;
            }
            case 2: {
                int choiceco;
                while (1) {
                    displayCommandesMenu(fileco);
                    scanf("%d", &choiceco);
                    //printf("------------------------------\n");
                      system("cls");

                    switch (choiceco) {
                        case 1:
                            addCommande(fileco);
                            break;
                        case 2:
                            displayCommandes(fileco);
                            break;
                        case 3:
                            searchCommande(fileco);
                            break;
                        case 4:
                            updateCommande(fileco);
                            break;
                        case 5:
                            deleteCommande(fileco);
                            break;
                        case 6:
                            fclose(fileco);
                             printf("G O O D   L U C K!\n");
                            return;
                            case 7:
                             fclose(filec);
                             fclose(fileco);
                             fclose(filep);
                             fclose(fileb);
                             fclose(files);
                            returnMain();
                            return;
                        default:
                            printf("Invalid choice!\n");
                    }
                }
                break;
            }
            case 3: {
                int choicep;
                while (1) {
                    displayProductsMenu(filep);
                    scanf("%d", &choicep);
                    //printf("------------------------------\n");
                      system("cls");

                    switch (choicep) {
                        case 1:
                            addProduct(filep);
                            break;
                        case 2:
                            displayProducts(filep);
                            break;
                        case 3:
                            searchProduct(filep);
                            break;
                        case 4:
                            updateProduct(filep);
                            break;
                        case 5:
                            deleteProduct(filep);
                            break;
                        case 6:
                            fclose(filep);
                             printf("G O O D   L U C K!\n");
                            return;
                            case 7:
                            returnMain();
                            return;

                        default:
                            printf("Invalid choice!\n");
                    }
                }
                break;
            }
            case 4: {
                int choiceb;
                while (1) {
                    displayBillsMenu(fileb);
                    scanf("%d", &choiceb);
                    //printf("------------------------------\n");
                      system("cls");

                    switch (choiceb) {
                        case 1:
                            addBill(fileb);
                            break;
                        case 2:
                            displayBills(fileb);
                            break;
                        case 3:
                            searchBill(fileb);
                            break;
                        case 4:
                            updateBill(fileb);
                            break;
                        case 5:
                            deleteBill(fileb);
                            break;
                        case 6:
                            fclose(fileb);
                            printf("G O O D   L U C K!\n");
                            return;
                            case 7:
                             fclose(filec);
                             fclose(fileco);
                             fclose(filep);
                             fclose(fileb);
                             fclose(files);
                            returnMain();
                            return;
                        default:
                            printf("Invalid choice!\n");
                    }
                }
                break;
            }
            case 5: {
                int choices;
                while (1) {
                    displaySuppliersMenu(files);
                    scanf("%d", &choices);
                    //printf("------------------------------\n");
                      system("cls");
                    switch (choices) {
                        case 1:
                            addSupplier(files);
                            break;
                        case 2:
                            displaySuppliers(files);
                            break;
                        case 3:
                            searchSupplier(files);
                            break;
                        case 4:
                            updateSupplier(files);
                            break;
                        case 5:
                            deleteSupplier(files);
                            break;
                        case 6:
                            fclose(files);
                            printf("G O O D   L U C K!\n");
                            return;
                            case 7:
                             fclose(filec);
                             fclose(fileco);
                             fclose(filep);
                             fclose(fileb);
                             fclose(files);
                             returnMain();
                             return;
                        default:
                            printf("Invalid choice!\n");
                    }
                }
                break;
            }
            case 6:
                fclose(filec);
                fclose(fileco);
                fclose(filep);
                fclose(fileb);
                fclose(files);
                printf("G O O D   L U C K!\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }

    } while (choice!= 6);
}

else {

    int attempts = 0;

    while (attempts < 2) {
        printf("--------------------------------------\n");
    printf("Username or Password Incorrect!\n");
    printf("Please Try again!\n");
    printf("--------------------------------------\n");

    printf("Enter Username :--> ");
    scanf("%s",input_username);
    //fgets(input_username, 20, stdin);
    //input_username[strcspn(input_username, "\n")] = 0; // Remove newline character

    printf("Enter Password :--> ");
    int i;
    for (i = 0; i < 20; i++) {
        input_password[i] = getch();
        if (input_password[i] == 13) break; // Check for Enter key press
        printf("*");
    }
    input_password[i] = '\0'; // Null-terminate the password string

    printf("\n");


  if (strcmp(username, input_username) == 0 && strcmp(password, input_password) == 0) {

    printf("\t\t\t\t\t -------------------\n");
    printf("\t\t\t\t\t *Login Successful!*\n");
    printf("\t\t\t\t\t -------------------\n");
    printf("\n");
    printf("\n");


      do {
        displayMainMenu();
        scanf("%d", &choice);
        //printf("--------------------------------------\n");
          system("cls");

        switch (choice) {
            case 1: {
                int choicec;
                while (1) {
                    displayClientsMenu(filec);
                    scanf("%d", &choicec);
                    //printf("------------------------------\n");
                      system("cls");

                    switch (choicec) {
                        case 1:
                            addClient(filec);
                            break;
                        case 2:
                            displayClients(filec);
                            break;
                        case 3:
                            searchClient(filec);
                            break;
                        case 4:
                            updateClient(filec);
                            break;
                        case 5:
                            deleteClient(filec);
                            break;
                        case 6:
                            fclose(filec);
                             printf("G O O D   L U C K!\n");
                            return;
                        case 7:
                             fclose(filec);
                             fclose(fileco);
                             fclose(filep);
                             fclose(fileb);
                             fclose(files);
                             returnMain();
                             return;
                        default:
                            printf("Invalid choice!\n");
                    }
                }
                break;
            }
            case 2: {
                int choiceco;
                while (1) {
                    displayCommandesMenu(fileco);
                    scanf("%d", &choiceco);
                    //printf("------------------------------\n");
                      system("cls");

                    switch (choiceco) {
                        case 1:
                            addCommande(fileco);
                            break;
                        case 2:
                            displayCommandes(fileco);
                            break;
                        case 3:
                            searchCommande(fileco);
                            break;
                        case 4:
                            updateCommande(fileco);
                            break;
                        case 5:
                            deleteCommande(fileco);
                            break;
                        case 6:
                            fclose(fileco);
                             printf("G O O D   L U C K!\n");
                            return;
                            case 7:
                             fclose(filec);
                             fclose(fileco);
                             fclose(filep);
                             fclose(fileb);
                             fclose(files);
                             returnMain();
                             return;
                        default:
                            printf("Invalid choice!\n");
                    }
                }
                break;
            }
            case 3: {
                int choicep;
                while (1) {
                    displayProductsMenu(filep);
                    scanf("%d", &choicep);
                   // printf("------------------------------\n");
                     system("cls");

                    switch (choicep) {
                        case 1:
                            addProduct(filep);
                            break;
                        case 2:
                            displayProducts(filep);
                            break;
                        case 3:
                            searchProduct(filep);
                            break;
                        case 4:
                            updateProduct(filep);
                            break;
                        case 5:
                            deleteProduct(filep);
                            break;
                        case 6:
                            fclose(filep);
                             printf("G O O D   L U C K!\n");
                            return;
                            case 7:
                             fclose(filec);
                             fclose(fileco);
                             fclose(filep);
                             fclose(fileb);
                             fclose(files);
                             returnMain();
                             return;

                        default:
                            printf("Invalid choice!\n");
                    }
                }
                break;
            }
            case 4: {
                int choiceb;
                while (1) {
                    displayBillsMenu(fileb);
                    scanf("%d", &choiceb);
                   // printf("------------------------------\n");
                     system("cls");

                    switch (choiceb) {
                        case 1:
                            addBill(fileb);
                            break;
                        case 2:
                            displayBills(fileb);
                            break;
                        case 3:
                            searchBill(fileb);
                            break;
                        case 4:
                            updateBill(fileb);
                            break;
                        case 5:
                            deleteBill(fileb);
                            break;
                        case 6:
                            fclose(fileb);
                             printf("G O O D   L U C K!\n");
                            return;
                            case 7:
                             fclose(filec);
                             fclose(fileco);
                             fclose(filep);
                             fclose(fileb);
                             fclose(files);
                             returnMain();
                             return;
                        default:
                            printf("Invalid choice!\n");
                    }
                }
                break;
            }
            case 5: {
                int choices;
                while (1) {
                    displaySuppliersMenu(files);
                    scanf("%d", &choices);
                    //printf("------------------------------\n");
                      system("cls");
                    switch (choices) {
                        case 1:
                            addSupplier(files);
                            break;
                        case 2:
                            displaySuppliers(files);
                            break;
                        case 3:
                            searchSupplier(files);
                            break;
                        case 4:
                            updateSupplier(files);
                            break;
                        case 5:
                            deleteSupplier(files);
                            break;
                        case 6:
                            fclose(files);
                             printf("G O O D   L U C K!\n");
                            return;
                            case 7:
                             fclose(filec);
                             fclose(fileco);
                             fclose(filep);
                             fclose(fileb);
                             fclose(files);
                             returnMain();
                             return;
                        default:
                            printf("Invalid choice!\n");
                    }
                }
                break;
            }
            case 6:
                fclose(filec);
                fclose(fileco);
                fclose(filep);
                fclose(fileb);
                fclose(files);
                printf("G O O D   L U C K!\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }

    } while (choice!= 6);
  }
else{
    attempts++; // Increment the attempts counter

        }
    }
     if (attempts == 2) {

        printf("\t\t\t\t\t ------------------------------------\n");
        printf("\t\t\t\t\t Maximum attempts reached. Exiting...\n");
        printf("\t\t\t\t\t ------------------------------------\n");


        return 0;

    }

    }
    break;
}
            case 2:{
    printf("\t\t\t\t\t\t---------------------------\n");
    printf("\n");
    printf("\t\t\t\t\t\t    *G O O D   L U C K!\n");
    printf("\n");
    printf("\t\t\t\t\t\t----------------------------\n");

                 //printf("G O O D   L U C K!\n");
                 return 0;
            }
            default:
                printf("Invalid choice!\n");
        }
//}while(choicel!=2);

 return 0;

}

