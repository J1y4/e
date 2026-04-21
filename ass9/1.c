#include<stdio.h>
#define MAX 50

void bestfit(int blocks[],int m,int process[],int n){
    int alloc[MAX];
    int frag[MAX];
    int totalIF=0;
    int totalFree=0;
    //Initialise allocation

    for(int i=0;i<n;i++){
        alloc[i]=-1;
        frag[i]=0;
    }
    for(int i=0;i<n;i++){
        int bestIdx = -1;
        for(int j=0;j<m;j++){
            if(blocks[j]>=process[i]){
                if(bestIdx==-1 || blocks[j]<blocks[bestIdx]){
                    bestIdx=j;
                }
            }
        }
        if(bestIdx!=-1){
            alloc[i]=bestIdx;
            frag[i]=blocks[bestIdx]-process[i];
            totalIF+=frag[i];
            blocks[bestIdx]-=process[i];
        }
    } 
    //Output

    printf("Best Fit Allocation\n");
    printf("Process\tSize\tBlock\tBlock Size\tInternal Fragmentation\n");

    for(int i=0;i<n;i++){
        if(alloc[i]!=-1){
    printf("P%d \t %d \t B%d \t %d \t %d\n",i+1,process[i],alloc[i]+1,process[i]+frag[i],frag[i]);

        }
        else printf("\nP%d, %d not allocated\n",i+1,process[i]);
    }
    for(int i=0;i<m;i++){
                totalFree+=blocks[i];

    }
    printf("\nTotal Internal Fragmentation: %d\n",totalIF);
     printf("\nTotal External Fragmentation: %d\n",totalFree);
}
void nextfit(int blocks[],int m,int process[],int n){
    int alloc[MAX];
    int frag[MAX];
    int totalIF=0;
            int totalFree=0;

    //Initialise allocation

    for(int i=0;i<n;i++){
        alloc[i]=-1;
        frag[i]=0;
    }
    int j=0; //pointer
    for(int i=0;i<n;i++){
        int count=0;
        while(count<m){
            if(blocks[j]>=process[i]){
                alloc[i]=j;
                frag[i]=blocks[j]-process[i];
                totalIF+=frag[i];
                blocks[j]-=process[i];
                break;
            }
            j=(j+1)%m;
            count++;
        }
    }
    //Output

    printf("Next Fit Allocation\n");
    printf("Process\tSize\tBlock\tBlock Size\tInternal Fragmentation\n");

    for(int i=0;i<n;i++){
        if(alloc[i]!=-1){
    printf("P%d \t %d \t B%d \t %d \t %d\n",i+1,process[i],alloc[i]+1,process[i]+frag[i],frag[i]);

        }
        else printf("\nP%d, %d not allocated\n",i+1,process[i]);
            

    }
    for(int i=0;i<m;i++){
            totalFree+=blocks[i];
    }
        printf("\nTotal Internal Fragmentation: %d\n",totalIF);
             printf("\nTotal External Fragmentation: %d\n",totalFree);


}

int main(){
    int m,n;
    int blocks[MAX];
    int process[MAX];
int blocksCopy1[MAX];
int blocksCopy2[MAX];

printf("Enter number of memory blocks:\n");
scanf("%d",&m);
printf("Enter the size of each block:\n");
for(int i=0;i<m;i++){
    scanf("%d",&blocks[i]);
    blocksCopy1[i]=blocks[i];
    blocksCopy2[i]=blocks[i];

}
printf("Enter number of processes:\n");
scanf("%d",&n);
printf("Enter size of each process:\n");
for(int i=0;i<n;i++){
    scanf("%d",&process[i]);
}
bestfit(blocksCopy1,m,process,n);
nextfit(blocksCopy2,m,process,n);


}
