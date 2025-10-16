/* 
dva zadene datumy a vysledkem je pocet dni mezi nima
moje reseni, dava uplne stejne vysledky jako to co navrho AI
vysledni "exe" soubor je o 1/3 mensi v porovnani z IA variantou
na rozdil od zdrojaku ktery mi navhl Microsoft copilot AI
si vystacim pouze se zakladni knihovnou <iostream>
co tedy chybi je osetreni vstupu <regex>
ale stim ja sem se nikdy moc nezabejval
*/

#include <iostream>

using namespace std;

string datum1, datum2, d1, m1, r1, d2, m2, r2; // d1 je string dne
int d_datum1, d_datum2, D1, M1, R1, D2, M2,R2; // napr. D1 je int dne
int aa,bb,cc,dd, suma = 0, suma2 = 0, prestupny;

// pole pocet dnu v mesicich
int a[]={0,31,28,31,30,31,30,31,31,30,31,30,31};
//       0  1  2  3  4  5  6  7 8  9 10  11  12

//funkce prestuny rok mezi ( plati pouze pro start-rok a end-rok ) 
int prestupny_rok_start_a_stop_rok (int rok) {
if (( rok % 4 == 0 ) && (( rok % 100 != 0) || ( rok % 400 == 0 ))) {
//cout<<"rok "<<rok<<" je prestupni rok"<<endl;
a[2]=29; // prestupny unor
}else{
a[2]=28; // NEprestupny unor	
}
return a[2];
}

// funkce prestuny rok mezi zadanymy letopocty ( pokud bude )
int prestupny_rok_mezi_zadanymy_roky (int rok) {
if (( rok % 4 == 0 ) && (( rok % 100 != 0) || ( rok % 400 == 0 ))) {
//cout<<"rok "<<rok<<" je prestupni rok"<<endl;
prestupny = 366; // prestupny rok
}else{
//cout<<"rok "<<rok<<" je NEprestupni rok"<<endl;
prestupny = 365; // Neprestupny rok
}
return prestupny;
}

int main() {
// zadani datum_1 ve tvaru DDMMRRRR
cout<<"zadejte prvni datum ve tvaru DDMMRRRR ( napr. 09122025 )"<<endl;
cin>>datum1;

d_datum1 = datum1.length();
//cout<<d_datum_1<<endl;

if ( d_datum1 != 8 ) {
cout<<"chybne zadani"<<endl;
system("pause");
return 1;
}

// zadani datum_2 ve tvaru ddmmrr
cout<<"zadejte druhe datum ve stejnem tvaru"<<endl;
cin>>datum2;

d_datum2 = datum2.length();
//cout<<d_datum2<<endl;

if ( d_datum2 != 8 ) {
cout<<"chybne zadani"<<endl;
system("pause");
return 1;
}

//substituce obou stringu datum1 a datum2 na jednotlivosti
d1 = datum1.substr(0,2);
//cout<<d1<<endl;
m1 = datum1.substr(2,2);
//cout<<m1<<endl;
r1 = datum1.substr(4,4);
//cout<<r1<<endl;

d2 = datum2.substr(0,2);
//cout<<d2<<endl;
m2 = datum2.substr(2,2);
//cout<<m2<<endl;
r2 = datum2.substr(4,4);
//cout<<r2<<endl;

// tisk rozashu od-do
//cout<<d1<<"."<<m1<<"."<<r1<<" --> "<<d2<<"."<<m2<<"."<<r2<<endl;

// prevod datovych typu string na int hodnoty
D1 = stof(d1); // stof() pøevede string d1 na int D1
//cout<<D1<<endl;
M1 = stof(m1);
//cout<<M1<<endl;
R1 = stof(r1);
//cout<<R1<<endl;
//
D2 = stof(d2);
//cout<<D2<<endl;
M2 = stof(m2);
//cout<<M2<<endl;
R2 = stof(r2);
//cout<<R2<<endl;

cout<<D1<<"."<<M1<<"."<<R1<<" --> "<<D2<<"."<<M2<<"."<<R2<<endl;

// kontrola jesli druhy zadany rok je vyssi a nebo stejni nez prvni zadany rok
// nesmi bej nizzsi
if ( R2 < R1 ) {
cout<<"chybne zadani"<<endl;
system("pause");
return 1;
}

// jestlize je stejnej R1 == R2 && M1 == M2 && D1 = D2
if ( R1 == R2 && M1 == M2 && D1 == D2 ) {
//cout<<"R1 == R2 && M1 == M2 && D1 == D2"<<endl;
cout<<"pocet dnu mezi daty "<<suma<<endl;
system("pause");
return 0;	
}


// kdyz je stejny zadany R1 == R2 && M1 == M2
if ( R1 == R2 && M1 == M2 ) {
//cout<<"R1 == R2 && M1 == M2"<<endl;
suma = D2 - D1;
cout<<"pocet dnu mezi daty "<<suma<<endl;
system("pause");
return 0;
}


// pokud je rok R1 a R2 stejny
// bude pocitat pouze pocet dnu v temze roce mezi dvema datumy ( 10.08.2000 az 26.11.2000 ) 
// samozdrejme druhy datum nesmy byt nizzsi nez prvni datum
if ( R1 == R2 ) {
//cout<<"R1 == R2"<<endl;
a[2] = prestupny_rok_start_a_stop_rok(R1); // nadefinuje a[2] na je/neni prestupni rok
suma += ( a[M1] - D1); // pocet dnu do konce zadaneho mesice += suma
//cout<<suma<<" -"<<endl;

suma += D2;
//cout<<D2<<endl;
//cout<<suma<<" --"<<endl;

// pripocte vsechny pocty dnu mesicu mezi v zadanem roce pro ( R1 == R2 )
for ( dd = M1+1; dd <= M2-1; dd++ ) {
//cout<<dd<<" - "<<a[dd]<<endl;
suma += a[dd];
}

cout<<"pocet dnu mezi daty "<<suma<<endl;
system("pause");
return 0;
}

// vypocet cisla dne pro datum1
a[2] = prestupny_rok_start_a_stop_rok(R1);
//cout<<a[2]<<endl;
int cislo_dne_datum1 = 0;
for ( aa = 0; aa <= M1 -1; aa++ ) {
cislo_dne_datum1 += a[aa];
}	
cislo_dne_datum1 += D1;
//cout<<"cislo_dne_datum1 "<<cislo_dne_datum1<<endl;

// dopocita pocet dnu od datum1 do konce roku tehoz roku
// zohledni pri tom jestli je prestupny nebo neprestupny rok
suma += (prestupny_rok_mezi_zadanymy_roky(R1) - cislo_dne_datum1);
//cout<<suma<<" zbyva dnu do konce roku R1"<<endl;

// vypocet cisla dne pro datum2
a[2] = prestupny_rok_start_a_stop_rok(R2);
//cout<<a[2]<<endl;
int cislo_dne_datum2 = 0;
for ( bb = 0; bb <= M2 -1; bb++ ) {
cislo_dne_datum2 += a[bb];
}	
cislo_dne_datum2 += D2;
//cout<<"cislo_dne_datum2 "<<cislo_dne_datum2<<endl;

// tady je to jiny pripocte k suma cislo dne pro datum2
suma += cislo_dne_datum2;

// napr. pro rozmezi let R1=2000 az R2=2005
// zapocte roky mezi 2001, 2002, 2003, 2004 
// a kazdy se spravnim poctem dnu podle prestupny nebo neprestupny rok
if ( R2 - R1 != 1 ) {
for ( cc = R1+1; cc <= R2-1; cc++ ) {
//cout<<cc<<"-"<<endl;
suma += (prestupny_rok_mezi_zadanymy_roky(cc));
//cout<<suma<<endl;
}
}

cout<<"pocet dnu mezi daty "<<suma<<endl;
system("pause");
return 0;
}


