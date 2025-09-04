#include<stdlib.h>
#include<stdio.h>
#include<math.h>
#include"ran2.c"
#define L 101
                   ////////// M --> agents, L--> choices
                   
// Fisher-Yates shuffle to randomize an array
void shuffle(int *array, int size, long *sd) {
    for (int i = size - 1; i > 0; i--) {
        int j = (int)(ran2(sd) * (i + 1));  // Pick a random index
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}


long sd=-937126283;          //////////////  first_choice[i]=j --> first choice of i-th agent is j-th location
int main()
{
  float g=501,rms,rms_rand;
  int n,NRUN=300,M = (int)(g * L + 0.5),first_choice[M],second_choice[M],location[M],population[L],flip[M],act,pop_rand[L];
  int i,t,TMAX=10000,sites[L],vac,sum,ii,limit,memory[M];
  float r,p,activity[TMAX],vacancy[TMAX],sig[TMAX],sig_rand[TMAX],dist[M],dist_rand[M];
  
  
   for(i=0;i<TMAX;i++)
    {
       activity[i]=0;
       vacancy[i]=0;
       sig[i]=0;
       sig_rand[i]=0;
    }
  
  for(i=0;i<M;i++) {dist[i]=0; dist_rand[i]=0;}
  
  for(n=0;n<NRUN;n++)
  {
    for(i=0;i<L;i++) {population[i]=0; pop_rand[i]=0;}
/*
    for(i=0;i<M;i++)
    {
      if(i<L) {first_choice[i]=i;} else{first_choice[i]=ran2(&sd)*L;}
     second_choice[i]=ran2(&sd)*L;
     
     if(ran2(&sd)<.5) {location[i]=first_choice[i]; population[first_choice[i]]++;}
     else {location[i]=second_choice[i]; population[second_choice[i]]++;}
     
    }
*/
    // Create a list of all locations and shuffle it
    for (i = 0; i < L; i++) sites[i] = i;
    shuffle(sites, L, &sd);  // Randomize site order

    // Assign first choices: First L agents get unique sites, rest are random
    for (i = 0; i < M; i++) {
        if (i < L) {
            first_choice[i] = sites[i];  // Randomly assigned unique sites
        } else {
            first_choice[i] = (int)(ran2(&sd) * L);  // Fully random for remaining agents
        }

        // Assign second choice, ensuring it's different from the first
        do {
            second_choice[i] = (int)(ran2(&sd) * L);
        } while (second_choice[i] == first_choice[i]);
    }

    // Assign initial locations randomly
    for (int i = 0; i < M; i++) {
        location[i] = (ran2(&sd) < 0.5) ? first_choice[i] : second_choice[i];
        population[location[i]]++;
        pop_rand[location[i]]++;
        memory[i]=0;
    }

    
    for(t=0;t<TMAX;t++)
    {
     //  printf("%d\n",t);
       for(i=0;i<M;i++) {flip[i]=0;}
       
       for(i=0;i<M;i++)
       {
          if(population[location[i]]>population[second_choice[i]]) {limit=population[second_choice[i]];} else {limit=population[first_choice[i]];}
         if(population[location[i]]>memory[i])
         {
           p=((population[location[i]]-memory[i])/2.)/population[location[i]];
         //  p=0.1;
           if(ran2(&sd)<p) {flip[i]=1;}
           else {flip[i]=0;}
         }
         
       }    
       
       for(i=0;i<M;i++)
       {
          if(flip[i])
          {
           //  printf("%d\n",population[location[i]]);
             memory[i]=population[location[i]];
            // printf("%d %d\n",i,memory[i]);
             if(location[i]==first_choice[i])
             {
               population[location[i]]--;
               location[i]=second_choice[i];
               population[location[i]]++;
             }
             else
             {
               population[location[i]]--;
               location[i]=first_choice[i];
               population[location[i]]++;
             }          
          }
       }
       
       act=0; vac=0; sum=0; rms=0; rms_rand=0;
       for(i=0;i<L;i++)
       {
     //    printf("%d %d %d\n",i,population[i],pop_rand[i]);
         if(population[i]>1) {act+=population[i]-1;}
         if(population[i]==0) {vac++;}
         sum+=population[i];
         dist[population[i]]++;
         dist_rand[pop_rand[i]]++;
         rms+=(g-population[i])*(g-population[i]);
         rms_rand+=(g-pop_rand[i])*(g-pop_rand[i]);
       }   
     
       activity[t]+=act/M;
       vacancy[t]+=(float)vac/L;
       sig[t]+=(float)rms/L;
       sig_rand[t]+=(float)rms_rand/L;
    }
 //end of time loop
    
   
      
  }
  
//end of realisation loop
  
  for(i=0;i<TMAX;i++)
  {
    printf("%d %f %f %f %f\n",i,activity[i]/NRUN,vacancy[i]/NRUN,sig[i]/NRUN,sig_rand[i]/NRUN);
  }
 
  for(i=0;i<M;i++)
  {
   // if(dist[i]>0 || dist_rand[i]>0) {printf("%d %f %f\n",i,dist[i]/NRUN,dist_rand[i]/NRUN);}
  }

}




