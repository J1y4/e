#include<stdio.h>
int main(){
    int blocks,processes;
    int block_size[50],proc_size[50];
    int i,j;
    int allocated[20]={0};
    int internal_frag=0;
    for(int i=0;i<20;i++){
        allocated[i]=-1;
    }


    printf("Enter the number of memory blocks: \n");
    scanf("%d",&blocks);
    printf("Enter size of each block: \n");
    for(int i=0;i<blocks;i++){
        scanf("%d",&block_size[i]);
    }
    printf("Enter number of processes: \n");
        scanf("%d",&processes);
     printf("Enter size of each process: \n");

    for(int i=0;i<processes;i++){
        scanf("%d",&proc_size[i]);
    }
    //Allocation

for(i=0;i<processes;i++){
    for( j=0;j<blocks;j++){
        if(block_size[j]>=proc_size[i]){
            allocated[i]=j;
            block_size[j]-=proc_size[i];
            break;
        }
    }
}

printf("Process No.\t Process Size \t Block No. \t\n");
for(int i=0;i<processes;i++){
    if(allocated[i]!=-1){
        printf("%d \t\t %d \t\t %d \t\t \n",i+1,proc_size[i],allocated[i]+1);
    }
    else printf("%d \t\t %d \t\t not allocated\n",i+1,proc_size[i]);

}

//External Fragmentation Calculation
int total_free=0;
for(int i=0;i<blocks;i++){
    total_free+=block_size[i];
}
printf("Total Fragmentation = %d\n",total_free);

}



