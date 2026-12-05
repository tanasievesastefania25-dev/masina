#define _CRT_SECURE_NO_WARNINGS
#include <string>
#include <iostream>
using namespace std; 
#include<fstream>


class Masina {
	private:
	string nume;
	float pret;
	int putere;
	public:
	//fara param
	Masina(){
	this->nume="N/A";
	this->pret=0;
	this->putere=0;
	}
	//cu param
	Masina(string nume, float pret, int putere) {
		if (nume.length() > 0) {
		this->nume=nume;
	}
		else {
			this->nume="N/A";
		}
		if (pret > 0)
		{
			this->pret=0;
		}
		else {
			this->pret=0;
		}
		if (putere > 0)
		{
			this->putere=0;
		}

	}
	//copy
	Masina(const Masina& m)
	{
		this->nume=m.nume;
		this->pret=m.pret;
		this->putere=m.putere;
	}
	~Masina()
	{
		
	}
	//<<
	friend ostream& operator<<(ostream& out, const Masina& m)
	{
		out<<"nume:"<<m.nume<<endl;
		out<<"pret:"<<m.pret<<endl;
		out<<"putere:"<<m.putere<<endl;
		return out;
	}
	//fisiere text 
	friend ofstream& operator<<(ofstream& f, const Masina& m)
	{
		f<<m.nume<<endl;
		f<<m.pret<<endl;
		f<<m.putere<<endl;
		return f;
	}
	friend ifstream& operator>>(ifstream& f, Masina& m)
	{
		f>>ws;
		getline(f,m.nume);
		f>>m.pret;
		f>>m.putere;
		return f;

	}
	//binar
	//scriere in fisier binar 
	//fac cast la char* pt ca e sir de caractere 
	//pun & la carac simple int float bool pt ca am nevoie de adr lor 
	//la un sir de carac nu mai e nevoie de cast 
	void scriereInFisierBinar(fstream& f)const
	{
		int a=this->nume.length();
		f.write((char*)&a,sizeof(a));
		f.write(this->nume.c_str(),a);
		f.write((char*)&this->pret,sizeof(this->pret));
		f.write((char*)&this->putere,sizeof(this->putere));
	}
	//citire binar 
	void citireDinFisierBinar(fstream& f)
	{
	int a =0;
	f.read((char*)&a,sizeof(a));
	char* aux=new char[a+1];
	f.read(aux,a);
	aux[a]='\0';
	this->nume=aux;
	delete[]aux;
	f.read((char*)&this->pret,sizeof(this->pret));
	f.read((char*)&this->putere,sizeof(this->putere));

	}

};
class Parcare {
	private:
	string denumire;
	int nrMasini;
	Masina* vector;
	public:
		Parcare()
		{
			this->denumire="N/A";
			this->nrMasini=0;
			this->vector=nullptr;
	}
	//cu param 
		Parcare(string denumire, int nrMasini, Masina* vector) {
			this->denumire=denumire;
			this->nrMasini=nrMasini;
			this->vector=new Masina[nrMasini];
			for(int i=0;i<nrMasini;i++)
			this->vector[i]=vector[i];
	}
		~Parcare()
		{
			delete[]this->vector;
	}
	//cpy
		Parcare(const Parcare& p)
		{
			this->denumire=p.denumire;
			this->nrMasini=p.nrMasini;
			this->vector=new Masina[p.nrMasini];
			for(int i=0;i<p.nrMasini;i++)
			this->vector[i]=p.vector[i];
			

	}
	//=
		Parcare& operator=(const Parcare& p)
		{
			if (this == &p)
			{
				return *this;
			}
			delete[]this->vector;
			this->denumire = p.denumire;
			this->nrMasini = p.nrMasini;
			this->vector = new Masina[p.nrMasini];
			for (int i = 0;i < p.nrMasini;i++)
				this->vector[i] = p.vector[i];
				return *this;
	}
	//<<
		friend ostream& operator<<(ostream& out, const Parcare& p)
		{
			out<<"denumire:"<<p.denumire<<endl;
			out<<"nrMasini:"<<p.nrMasini<<endl;
			for (int i = 0;i < p.nrMasini;i ++ )
			{
				out<<"masini:"<<p.vector[i]<<endl;
				
			}
			out<<endl;
			return out;
	}

	//getter si setter pt o sg masina 
		Masina getMasina(int index)const {
			if (index >= 0 && index < this->nrMasini) {
				return this->vector[index];

			}
			return Masina();
	}
		void setMasini(const Masina* vector, int nrMasini) {
			if (vector != nullptr && nrMasini > 0) {
				Masina* copie=new Masina[nrMasini];
				for (int i = 0;i < nrMasini;i++) {
					copie[i]=vector[i];
				}
				delete[]this->vector;
				this->vector=copie;
				this->nrMasini=nrMasini;
			}
	}
		/*void adaugaMasina(const Masina& masina)
		{
			Masina** copie=new Masina*[nrMasini+1];
			for (int i = 0;i < nrMasini + 1;i++)
			{
				copie[i]=this->vectorMasini[i];
			}*/
	//fisier txt 
		friend ofstream& operator<<(ofstream& f, const Parcare& p)
		{
			f<<p.denumire<<endl;
			f<<p.nrMasini<<endl;
			for(int i=0;i<p.nrMasini;i++)
			f<<p.vector[i];
			return f;

	}
		friend ifstream& operator>>(ifstream& f, Parcare& p)
		{
			f>>ws;
			getline(f,p.denumire);
			//pt pointer 
			int n=0;
			f>>n;
			delete[]p.vector;
			if (n > 0)
			{
				p.nrMasini=n;
				p.vector=new Masina[n];
				for(int i=0;i<n;i++)
				f>>p.vector[i];
			}
			else {
				p.nrMasini=0;
				p.vector=nullptr;
			}
			return f;
	}
	//binar 
	//scriere 
	void scriereInFisierBinar(fstream& f)const
	{
	int a=this->denumire.length();
	f.write((char*)&a,sizeof(a));
	f.write(this->denumire.c_str(),a);
	f.write((char*)&this->nrMasini,sizeof(this->nrMasini));
	for(int i=0;i<this->nrMasini;i++)
	this->vector[i].scriereInFisierBinar(f);
	}
	//citire
	void citireDinFisierBinar(fstream& f)
	{
		int a=0;
		f.read((char*)&a,sizeof(a));
		char* aux =new char[a+1];
		f.read(aux,a);
		aux[a]='\0';
		this->denumire=aux;
		delete[]aux;

		int n=0;
		f.read((char*)&n,sizeof(n));
		delete[]this->vector;
		if (n > 0)
		{
			this->nrMasini=n;
			this->vector=new Masina[n];
			for(int i=0;i<n;i++)
			this->vector[i].citireDinFisierBinar(f);
		}
		else {
			this->nrMasini=0;
			this->vector=nullptr;
		}
	}

};
class ParcarePointer {
	private:
	int nrMasini;
	Masina** vectorMasini;
	public:
		ParcarePointer() {
			this->nrMasini=0;
			this->vectorMasini=nullptr;
	}
	//cu param
		ParcarePointer(int nrMasini,Masina** vectrorMasini) {
		this->nrMasini=nrMasini;
		this->vectorMasini=new Masina*[nrMasini];
		for (int i = 0;i < nrMasini;i++)
		{
			this->vectorMasini[i]=vectorMasini[i];
		}

	}
		ParcarePointer(const ParcarePointer& pp) {
				this->nrMasini = pp.nrMasini;
				this->vectorMasini = new Masina * [pp.nrMasini];
				for (int i = 0;i < pp.nrMasini;i++)
				{
					this->vectorMasini[i] = pp.vectorMasini[i];
				}
				
				}
//=
		ParcarePointer& operator=(const ParcarePointer& pp)
		{
			if (this == &pp)
			{
				return *this;
			}
			delete[]this->vectorMasini;
			this->nrMasini = pp.nrMasini;
			this->vectorMasini = new Masina * [pp.nrMasini];
			for (int i = 0;i < pp.nrMasini;i++)
			{
				this->vectorMasini[i] = pp.vectorMasini[i];
			}
			return *this;

}
		~ParcarePointer() {
			delete[] this->vectorMasini;
				}
		friend ostream& operator<<(ostream& out, ParcarePointer pp)
		{
			out<<"nr masini"<<pp.nrMasini<<endl;
			for (int i = 0;i < pp.nrMasini;i++) {
				out<<"masini:"<<*pp.vectorMasini[i]<<endl;


			}

			return out;
}

};
int main()
{
//pt masina 
Masina m;
cout<<m<<endl;

Masina m1("Mazda",12000,2000);
cout<<m1<<endl;
Masina m2=m1;
cout<<m2<<endl;
m=m1;
cout<<m1<<endl;
Masina m3("Audi",23000,3000);
//fisier txt 
ofstream foutM("masina.txt");
foutM<<m1;
foutM.close();
Masina m4;
ifstream finM("masina.txt");
finM>>m4;
finM.close();
cout<<"masina citita din text"<<endl<<m4<<endl;

//fisier binar
fstream fbM("masina.bin",ios::binary|ios::out);
m3.scriereInFisierBinar(fbM);
fbM.close();
Masina m5;
fstream fcM("masina.bin",ios::binary|ios::in);
m5.citireDinFisierBinar(fcM);
fcM.close();
cout<<"Masina citita din binar:"<<endl<<m5<<endl;


//PARCARE

cout<<"+++++PARCARE+++++++"<<endl;
Parcare p;
cout<<p<<endl;

Masina v[]={m1,m2};
Parcare p1("parcare centru",2,v);
cout<<p1<<endl;

Parcare p2=p1;
cout<<p2<<endl;
 m1=m2;
 cout<<m1<<endl;
 //getter si setter
 cout<<p1.getMasina(0)<<endl;
 cout<<p1.getMasina(10)<<endl;
 Masina v2[] = {m2,m3,m1};
 p2.setMasini(v2,3);
 cout<<p2<<endl;
 

 //fisiere text
 ofstream foutP("parcare.txt");
 foutP<<p1;
 foutP.close();

 Parcare p3;
 ifstream finP("fisiere.txt");
 finP>>p3;
 finP.close();
 cout<<"Parcare citita din text"<<endl<<p3<<endl;

 //fisier binar
 fstream fbP("parcare.bin",ios::binary| ios::out);
 p1.scriereInFisierBinar(fbP);
 fbP.close();

 Parcare p4;
 fstream fcP("parcare.bin",ios::binary| ios::in);
 p4.citireDinFisierBinar(fcP);
 fcP.close();
 cout<<"parcare citita din binar:"<<endl<<p4<<endl;




}