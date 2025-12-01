#include<stdio.h>
#include<string.h>
#include<time.h>

struct Transaction {
    char date[20];
    char type[20];
    float amount;
};

struct Account {
    char name[50];
    int accNo;
    int type;
    float balance;
    char created[20];
    char lastTrans[20];
    struct Transaction history[100];
    int hCount;
};

void getDate(char* d) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(d, "%02d-%02d-%04d", tm.tm_mday, tm.tm_mon+1, tm.tm_year+1900);
}

float getMin(int t) {
    if(t==1) return 1000;
    if(t==2) return 5000;
    return 10000;
}

float getInterest(int t) {
    if(t==1) return 4;
    if(t==3) return 7;
    return 0;
}

int main() {
    struct Account a[100], temp;
    int n=0, i=0, j, choice, acc, found;
    float amt;

    do {
    	printf("===== Bank Account Management system ======");
        printf("\n1 Create\n2 Deposit\n3 Withdraw\n4 Show Account\n5 Show History\n6 Interest\n7 Exit\n");
        scanf("%d",&choice);

        if(choice==1) {
            printf("Name: ");
            scanf("%s", a[n].name);

            printf("Account Number: ");
            scanf("%d", &a[n].accNo);

            printf("Type (1-Savings 2-Current 3-FD): ");
            scanf("%d", &a[n].type);

            a[n].balance = getMin(a[n].type);

            getDate(a[n].created);
            strcpy(a[n].lastTrans, a[n].created);

            a[n].hCount = 0;

            strcpy(a[n].history[a[n].hCount].type, "Created");
            a[n].history[a[n].hCount].amount = a[n].balance;
            strcpy(a[n].history[a[n].hCount].date, a[n].created);
            a[n].hCount++;

            n++;
        }

        if(choice==2) {
            printf("Account Number: ");
            scanf("%d",&acc);
            found = 0;

            for(i=0;i<n;i++) {
                if(a[i].accNo == acc) {
                    printf("Amount: ");
                    scanf("%f",&amt);

                    a[i].balance += amt;
                    getDate(a[i].lastTrans);

                    strcpy(a[i].history[a[i].hCount].type, "Deposit");
                    a[i].history[a[i].hCount].amount = amt;
                    getDate(a[i].history[a[i].hCount].date);
                    a[i].hCount++;

                    found = 1;
                }
            }
            if(!found) printf("Not found\n");
        }

        if(choice==3) {
            printf("Account Number: ");
            scanf("%d",&acc);
            found = 0;

            for(i=0;i<n;i++) {
                if(a[i].accNo == acc) {
                    printf("Amount: ");
                    scanf("%f",&amt);

                    if(a[i].balance - amt >= getMin(a[i].type)) {
                        a[i].balance -= amt;
                        getDate(a[i].lastTrans);

                        strcpy(a[i].history[a[i].hCount].type, "Withdraw");
                        a[i].history[a[i].hCount].amount = amt;
                        getDate(a[i].history[a[i].hCount].date);
                        a[i].hCount++;
                    }
                    else printf("Below minimum balance\n");

                    found = 1;
                }
            }
            if(!found) printf("Not found\n");
        }

        if(choice==4) {
            printf("Account Number: ");
            scanf("%d",&acc);
            found = 0;

            for(i=0;i<n;i++) {
                if(a[i].accNo == acc) {
                    printf("%s %d\n", a[i].name, a[i].accNo);
                    printf("Balance: %.2f\n", a[i].balance);
                    printf("Created: %s\n", a[i].created);
                    printf("Last Transaction: %s\n", a[i].lastTrans);
                    found = 1;
                }
            }
            if(!found) printf("Not found\n");
        }

        if(choice==5) {
            printf("Account Number: ");
            scanf("%d",&acc);
            found = 0;

            for(i=0;i<n;i++) {
                if(a[i].accNo == acc) {
                    for(j=0;j<a[i].hCount;j++)
                        printf("%s %s %.2f\n", a[i].history[j].date, a[i].history[j].type, a[i].history[j].amount);
                    found = 1;
                }
            }
            if(!found) printf("Not found\n");
        }

        if(choice==6) {
            printf("Account Number: ");
            scanf("%d",&acc);
            found = 0;

            for(i=0;i<n;i++) {
                if(a[i].accNo == acc) {
                    float rate = getInterest(a[i].type);
                    float inter = a[i].balance * rate / 100;
                    printf("Interest: %.2f\n", inter);
                    found = 1;
                }
            }
            if(!found) printf("Not found\n");
        }

    } while(choice != 7);

    return 0;
}

