#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
FILE *fis;
FILE *fin;
FILE *fio;
struct Player
{
   char *firstName;
   char *secondName;
   int points;
   struct Player *next;
};
typedef struct Player nodeP;
struct Team
{
   char *teamName;
   int nrPlayers;
   float avgPoints;
   nodeP *tPlayers;
   struct Team *next;
};
typedef struct Team nodeT;


struct Meci
{
   nodeT *team1, *team2;
   struct Meci *next;
};
typedef struct Meci nodeM;
struct Q
{
   nodeM *front, *rear;
};
typedef struct Q Queue;
struct Stiva
{
   nodeT *team;
   struct Stiva *next;
};
typedef struct Stiva nodeS;
typedef int Data ;
struct N
{
   nodeT *val; // datele efective
   struct N *left, *right;// legatura catre subarborii din stanga si dreapta
};
typedef struct N nodeA ;
nodeP *readPlayer()
{
   nodeP *newNode;
   newNode = (nodeP *)malloc(sizeof(nodeP));
   newNode->firstName = (char *)malloc(50 * sizeof(char));
   newNode->secondName = (char *)malloc(50 * sizeof(char));
   fscanf(fis, "%s%s%d", newNode->firstName, newNode->secondName, &newNode->points);
   newNode->next = NULL;
   return newNode;
}
void addAtEndP(nodeP **headP, nodeP *p)
{
   if (*headP == NULL)
   {
      *headP = p;
   }
   else
   {
      nodeP *cur;
      cur = *headP;
      while (cur->next != NULL)
      {
         cur = cur->next;
      }
      cur->next = p;
   }
}
nodeT *readTeam()
{
   int i, s = 0;
   nodeP *p, *headP = NULL;
   nodeT *newNodeT;
   newNodeT = (nodeT *)malloc(sizeof(nodeT));
   newNodeT->teamName = (char *)malloc(50 * sizeof(char));
   fscanf(fis, "%d", &newNodeT->nrPlayers);
   fgets(newNodeT->teamName, 50 * sizeof(char), fis);
   newNodeT->avgPoints = 0;
   newNodeT->tPlayers = NULL;
   newNodeT->next = NULL;
   while (newNodeT->teamName[0] == ' ')
      newNodeT->teamName = newNodeT->teamName + 1;
   int l = strlen(newNodeT->teamName);
   while (!isalnum(newNodeT->teamName[l - 1]))
   {
      newNodeT->teamName[l - 1] = 0;
      l = strlen(newNodeT->teamName);
   }
   for (i = 1; i <= newNodeT->nrPlayers; i++)
   {
      p = readPlayer();
      s = s + p->points;
      addAtEndP(&newNodeT->tPlayers, p);
   }
   newNodeT->avgPoints = (float)s / newNodeT->nrPlayers;
   return newNodeT;
}
void addAtEndT(nodeT **headT, nodeT *t)
{
   if (*headT == NULL)
   {
      *headT = t;
   }
   else
   {
      nodeT *cur;
      cur = *headT;
      while (cur->next != NULL)
      {
         cur = cur->next;
      }
      cur->next = t;
   }
}
void addAtBeghiningT(nodeT **headT, nodeT *t)
{
   t->next = *headT;
   *headT = t;
}
void addAtBeghiningT2(nodeT **headT2, nodeT *t2)
{
   t2->next = *headT2;
   *headT2 = t2;
}
void printP(nodeP *headP)
{
   while (headP != NULL)
   {
      printf("%s ", headP->firstName);
      headP = headP->next;
   }
   printf("\n");
}
void printT(nodeT *headT)
{
   while (headT != NULL)
   {
      printf("%s %d %f\n", headT->teamName, headT->nrPlayers, headT->avgPoints);
      printP(headT->tPlayers);
      headT = headT->next;
   }
   printf("\n");
}
void printTfile(nodeT *headT)
{
   while (headT != NULL)
   {
      fprintf(fin, "%s\n", headT->teamName);
      headT = headT->next;
   }
}
void printTRfile(nodeT *headT)
{
   if (headT != NULL)
   {
      printTRfile(headT->next);
      fprintf(fin, "%s", headT->teamName);
   }
}
void deleteT(nodeT **headT, float v)
{
   if (*headT == NULL)
      return;

   nodeT *headcopy = *headT;
   if (headcopy->avgPoints == v)
   {
      *headT = (*headT)->next;
      free(headcopy);
      return;
   }

   nodeT *prev = *headT;
   headcopy = headcopy->next;
   while (headcopy != NULL)
   {
      if (headcopy->avgPoints == v)
      {
         prev->next = headcopy->next;
         free(headcopy);
         return;
      }
      else
      {
         prev = headcopy;
         headcopy = headcopy->next;
      }
   }
}
float minPoints(nodeT *headT)
{
   float vmin = headT->avgPoints;
   while (headT != NULL)
   {
      if (vmin > headT->avgPoints)
         vmin = headT->avgPoints;
      headT = headT->next;
   }

   return vmin;
}
Queue *createQueue()
{
   Queue *q;
   q = (Queue *)malloc(sizeof(Queue));
   if (q == NULL)
      return NULL;
   q->front = q->rear = NULL;
   return q;
}
void enQueue(Queue *q, nodeT *t1, nodeT *t2)
{
   nodeM *newNode = (nodeM *)malloc(sizeof(nodeM));
   newNode->team1 = t1;
   newNode->team2 = t2;
   newNode->next = NULL;
   fprintf(fin, "%-32s - %32s\n", t1->teamName, t2->teamName);
   if (q->rear == NULL)
      q->rear = newNode;
   else
   {
      (q->rear)->next = newNode;
      (q->rear) = newNode;
   }
   if (q->front == NULL)
      q->front = q->rear;
}
void enQueue2(Queue *q, nodeT *t1, nodeT *t2)
{
   nodeM *newNode = (nodeM *)malloc(sizeof(nodeM));
   newNode->team1 = t1;
   newNode->team2 = t2;
   newNode->next = NULL;

   fprintf(fin, "%-32s - %32s\n", t1->teamName, t2->teamName);
   if (q->rear == NULL)
      q->rear = newNode;
   else
   {
      (q->rear)->next = newNode;
      (q->rear) = newNode;
   }
   if (q->front == NULL)
      q->front = q->rear;
}
int isEmptyQ(Queue *q)
{
   return (q->front == NULL);
}

nodeT *deQueue(Queue *q)
{
   nodeM *aux;
   nodeT *t = NULL;
   nodeT *t1, *t2, *d;
   if (isEmptyQ(q))
      return NULL;
   aux = q->front;
   t1 = aux->team1;
   t2 = aux->team2;

   q->front = (q->front)->next;
   if (q->front == NULL)
      q->rear = NULL;
   free(aux);
   if (t1->avgPoints > t2->avgPoints)
      d = t1;
   else
      d = t2;
   d->avgPoints++;
   return d;
}

int isEmptyS(nodeS *s)
{
   return (s == NULL);
}
void push(nodeS **top, nodeT *t)
{
   nodeS *newNode = (nodeS *)malloc(sizeof(nodeS));
   newNode->team = t;
   newNode->next = *top;
   *top = newNode;
}
nodeT *pop(nodeS **top)
{
   if (isEmptyS(*top))
      return NULL;
   nodeS *temp = (*top);
   nodeT *aux = temp->team;
   *top = (*top)->next;
   free(temp);
   return aux;
}
void deleteQueue(Queue *q)
{
   nodeM *aux;
   while (!isEmptyQ(q))
   {
      aux = q->front;
      q->front = q->front->next;
      free(aux);
   }
   free(q);
}
void afisS(nodeS *s)
{
   while (s)
   {
      fprintf(fin, "%-34s-  %.2f\n", s->team->teamName, s->team->avgPoints);
      s = s->next;
   }
}
nodeT *newteamlist(nodeT *t)
{
   nodeP *p, *headP = NULL;
   nodeT *newNodeT;
   newNodeT = (nodeT *)malloc(sizeof(nodeT));
   newNodeT->teamName = (char *)malloc(50 * sizeof(char));
   newNodeT->nrPlayers=t->nrPlayers;
   strcpy(newNodeT->teamName,t->teamName);
   newNodeT->avgPoints = t->avgPoints;
   newNodeT->tPlayers = t->tPlayers;
   newNodeT->next = NULL;
   return newNodeT;
}
nodeA *newNode(nodeT *t)
{
   nodeA *node = (nodeA *)malloc(sizeof(nodeA));
   node->val = t;
   node->left = node->right = NULL;
   return node;
}
nodeA *insert(nodeA *node,nodeT *key)
{
   // daca (sub ) arborele este gol , creaza nod
   if (node == NULL)
      return newNode(key);
   // altfel , coboara la stanga sau dreapta
   if (key->avgPoints < node->val->avgPoints||((key->avgPoints==node->val->avgPoints)&&strcmp(key->teamName,node->val->teamName)<0))
      node->left = insert(node->left, key);
   else //if (key->avgPoints > node->val->avgPoints)
      node->right = insert(node->right, key);
   // ! pointerul node se intoarce nemodificat pe acest return
   return node;
} // !nu se adauga elemente egale
void inordine (nodeA *node)
{
   if (node->right!=NULL)
   inordine (node->right);
   fprintf(fin, "%-34s-  %.2f\n", node->val->teamName, node->val->avgPoints);
   if (node->left!=NULL)
   inordine (node->left);
}
int main(int argc, char *argv[])
{
   fio = fopen(argv[1], "r");
   if (fio == NULL)
   {
      printf("eroare deschidere fisier %s\n ", argv[1]);
      exit(1);
   }
   int task1, task2, task3, task4;
   fscanf(fio, "%d%d%d%d", &task1, &task2, &task3, &task4);
   fis =fopen (argv[2],"r");
   if (fis == NULL)
   {
      printf("eroare deschidere fisier %s\n ", argv[2]);
      exit(1);
   }
   if (task1 == 1)
   {
      int n, i, nrteam, nrramas = 1;
      nodeT *t, *headT = NULL;//declarare cap lista echipa (nodeT e structura pt echipa, headT e capul listei)
      fscanf(fis, "%d", &nrteam);
      for (int j = 1; j <= nrteam; j++)
      {
         t = readTeam();// citim echipa si jucatorii ei si creaza un nod de tip nodeT
         addAtBeghiningT(&headT, t);// adaugam echipa la inceputul listei
      }
      while (nrramas * 2 <= nrteam)// calculez cate echipe trebuie sa ramana (putrere a lui 2)
      {
         nrramas = nrramas * 2;
      }
      float v;
      for (int j = 1; j <= nrteam - nrramas; j++)
      {
         v = minPoints(headT);// calculeaza echipa cu cel mai mic punctaj
         deleteT(&headT, v);//stergem echipa cu cel mai mic punctaj
      }
      fin = fopen(argv[3], "w");
      if (fin == NULL)
      {
        printf("eroare deschidere fisier %s\n ", argv[3]);
         exit(1);
      }
      printTfile(headT);// afiseaza echipele ramase in lista (afiseaza toata lista)
      if (task2 == 1)
      {  
         //pt crearea cozii de mechiuri, prima data luam echipele din lista de echipe iar la restul rudelor luam echipele din stiva

         int runda = 1;
         Queue *q;// declaram coada (in coada avem elemente de tip meci care au cate 2 echipe)
         nodeT *team1, *team2;// cele 2 echipe
         nodeS *stackTop = NULL;// declaram varful stivei
         fprintf(fin, "\n--- ROUND NO:%d\n", runda);
         q = createQueue(); //creez coada (aloc memorie pt coada + facem front si rear nule)
         team1 = headT;// team 1 e capul listei de team
         team2 = headT->next;// team 2 e al 2-lea elem din lista
         while (team1 != NULL && team2 != NULL)// cat timp avem echipe in lista de echipe
         {
            enQueue(q, team1, team2);// adaugam echipele in queue si le afisam
            team1 = team1->next->next;
            if (team1)
               team2 = team2->next->next;
         }
         while (!isEmptyQ(q))//cat timp am mechiuri in coada
         {
            team1 = deQueue(q);//scoate primul meci din coada si returneaza echipa castigatoare
            if (team1)
               push(&stackTop, team1);//pune echipa in varful stivei
         }
         nrramas = nrramas / 2;//am injumatatit echipele ramase
         deleteQueue(q);//sterge coada
         nodeS *s1 = stackTop; //initializam s1 cu varful stivei
         nodeT *t2, *headT2 = NULL;
         while (nrramas >= 1)//cat timp mai avem echipe
         {
            fprintf(fin, "\nWINNERS OF ROUND NO:%d\n", runda);
            afisS(stackTop);//afisam castigatorii
            runda++;//crestem nr rundei
            if (nrramas > 1)//cat timp mai avem mechiuri
               fprintf(fin, "\n--- ROUND NO:%d\n", runda);
            q = createQueue();//creez coada (aloc memorie pt coada + facem front si rear nule)
            team1 = pop(&stackTop);//scoate echipa 1 din coada
            if (team1)
            {
               if (nrramas == 8)//pt pct 3(creez o noua lista cu ultimii 8 jucatori)
               {
                  t2=newteamlist(team1);
                  addAtBeghiningT2(&headT2,t2);
               }
               team2 = pop(&stackTop); //scoate echipa 2 din coada
               if (nrramas == 8)
               {
                  t2=newteamlist(team2);
                  addAtBeghiningT2(&headT2,t2);
               }
            }
            while (team1 != NULL && team2 != NULL) //cat timp am gasit 2 echipe in stiva
            {
               enQueue2(q, team1, team2); // adaugam echipele in queue si le afisam
               team1 = pop(&stackTop); //scoate echipa 1 din coada
               if (team1)
               {
                  if (nrramas == 8)
                  {
                     t2 = newteamlist(team1);
                     addAtBeghiningT2(&headT2, t2);
                  }
                  team2 = pop(&stackTop); // scoate echipa 2 din coada
                  if (nrramas == 8)
                  {
                     t2 = newteamlist(team2);
                     addAtBeghiningT2(&headT2, t2);
                  }
               }
            }
            while (!isEmptyQ(q))//cat timp coada nu e goala
            {
               team1 = deQueue(q);//sterg mechiul din coada si returneaza echipa castigatoare
               push(&stackTop, team1);//pune echipa castigatoare in stiva
            }
            nrramas = nrramas / 2; //am injumatatit nr de echipe
            deleteQueue(q); //stergem coada
         }
         if (task3==1)
         {

            fprintf (fin,"\nTOP 8 TEAMS:\n");
            nodeA *root = NULL;// declaram radacina arborelui binar de cautare
            while (headT2 != NULL)
            {
               root = insert (root ,headT2);//inseram un nod nou in arbore (dc echipa are avreage points mai mic, adaugam nodul in stanga altfel in dreapta)
               headT2 = headT2->next;//luam urmatorul elem din lista noua
            }
            inordine ( root );//parcurgem arborele Dreapta Radacina Stanga(nu SRD) si afisam echipele in functie de punctaj (descrescator)
         }
      }
      fclose(fin);
   }

   fclose(fis);
   fclose(fio);
   return 0;
}