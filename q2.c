/*A space research organization is developing a simulation to track the fuel levels of a
spacecraft as it travels between multiple planets. During its journey, the spacecraft consumes a fixed
amount of fuel at each planetary stop due to thrust and atmospheric entry. However, when it passes
through certain gravitational zones, it regenerates some fuel because of gravitational assists that
reduce energy usage. Additionally, after every fourth planetary stop, the spacecraft undergoes a
“solar recharge,” where its solar panels absorb extra energy from nearby stars, increasing its fuel
reserves. The mission control team wants to model this behavior using a recursive function
calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets) that
prints the remaining fuel after each planet in the format "Planet X: Fuel Remaining = Y", and
determines whether the spacecraft can complete its journey. The base case occurs when either the
fuel is exhausted or all planets have been visited, and the recursive case handles fuel adjustments for
each subsequent planet.*/
#include<stdio.h>
int calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets) 
{
    if( planet>totalPlanets)
    {
        return 1;
    }
    else if(fuel<=0)
    {
        return 0;
    }
    else
    {
        fuel=fuel-consumption;
        if(planet%5==0)
        {
            fuel=fuel+recharge;
        }
         if(planet%4==0)
        {
            fuel=fuel+solarBonus;
        }
        printf("\n Planet %d: Fuel Remaining = %d",planet,fuel);
        return calculateFuel( fuel,  consumption,  recharge, solarBonus,  planet+1,  totalPlanets);
    }

}
int main()
{
    int fuel, consumption, recharge, solarBonus,  planet,totalPlanets;
    printf("\n Enter initial fuel:");
    scanf("%d",&fuel);
    printf("\n Enter the default consumption for every visit to planet:");
    scanf("%d",&consumption);
    printf("\n Enter Total number of planets:");
    scanf("%d",&totalPlanets);
    printf("\n  Spacecraft regenerates some fuel when it passes a planet that is a multiple of 5 ");
    printf("\n  Spacecraft undergoes a solar recharge when it passes a planet that is a multiple of 4 ");
    recharge=2;
    solarBonus=8;
    int determine=calculateFuel( fuel,  consumption, recharge, solarBonus, 1, totalPlanets);
    if(determine==0)
    {
        printf("\nSpacecraft is unsuccessful ");
    }
    else{
        printf("\n Spacecraft is Successful");
    }

}
