Descriere :
Programul LanParty implementeaza un sistem de turneu. La turneu se incriu mai multe echipe cu numar diferiti de jucatori, fiecare jucator avand un punctaj propiu. Programul determina meciurile si echipele castigatoare in functie de media punctajelor jucatorilor. Se va afisa echipa castigatoare cat si ultimele 8 echipe ramase in concurs.

Functionalitati : 
Task 1
Scop. Crearea listei de echipe participante
Acest task simulează înscrierea echipelor participante. Fiecare jucător înscris în concurs are asociat un nume, un prenume și un punctaj, ce reprezintă experiența lui. La înscriere, mai mulți participanți aleg să concureze într-o echipă, pentru care aleg un nume. Punctajul echipei la înscriere este media aritmetică a punctelor de experiențăcorespunzătoare jucătorilor din echipa respectiva. Un turneu poate găzdui un număr de n echipe, unde n este putere a lui 2. În cazul încare în concurs se înscriu un număr de echipe ce nu este putere a lui 2, este necesară o selecție, pentru eliminarea echipelor în plus. Criteriul de selecție este punctajul echipei. 

Task 2
Scop. Simularea turneului
Echipele rezultate din selecția de la punctul anterior vor intra în turneu, care se desfășoară în runde. La fiecare rundă, câte două echipe participă într-un meci, ce va fi câștigat de echipa cu punctaj mai mare. În cazul unui meci în care ambele echipe au același punctaj, se va alege prima echipa adaugată în meciul disputat. În urma victoriei, punctajul fiecărui jucător din echipa câștigătoare crește cu 1. Echipele câștigătoare la această rundă trec în runda următoare.

Task 3
Scop. Afișarea rezultatelor
Clasamentul primelor 8 echipe va fi reprezentat sub forma unui arbore binar de căutare, în care elementele sunt ordonate în funcție de punctajul echipelor. În cazul în care două echipe au același punctaj, ordonarea se va realiza în funcție de nume, descrescător.

Technologii folosite :
Limbajul folosit : c

Pentru Task-ul 1 s-au folosit liste. Pentru Task-ul 2 s-au folosit stive si cozi iar pentru Task-ul 3 s-au folosit arbori binari de cautare.

Executabilul LanParty poate fi rulat pe orice calculator utilizand urmatoarea linie de comanda : lanParty c.in d.in out.out




