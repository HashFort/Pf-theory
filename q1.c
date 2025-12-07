#include<stdio.h>
#include<math.h>
float calculateRepayment(float loan, float interestRate, int years,float annual,int cyears)
{
    float interestpay;
    if(cyears>years|| loan<=0)
    {
        printf("\n Total repayment amount is: %.2f",(annual*years));
     return 0;
    }
    else
    {   
      interestpay=loan*(interestRate);
        loan=loan+interestpay-annual;
        if(loan<0) loan=0;
       printf("\n Year %d: Remaining loan = %.2f",cyears,loan);
      return calculateRepayment( loan, interestRate, years,annual,cyears+1);
         
     
    }
}
int main()
{
    float loan,interestRate,annual;
     int years;
    printf("\n Enter the Loan Amount:");
    scanf("%f",&loan);
    printf("\n Enter the Interest:");
    scanf("%f",&interestRate);
    interestRate=interestRate/100;
    printf("\n Enter the amount of years remaining for repayment:");
    scanf("%d",&years);
         annual=(loan*interestRate*pow(1+interestRate,years))/(pow(1+interestRate,years)-1);
    calculateRepayment(loan, interestRate, years,annual,1);
}
/*Recursion simplifies the loan repayment problem by breaking it into smaller subproblems 
(repayment for the remaining years) while keeping track of loan balances year by year. 
It’s ideal for scenarios where calculations are sequential but state needs to persist across steps,
 like interest application and extra payments.*/