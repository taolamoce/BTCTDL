#include <iostream>
#include <conio.h>
#include <stdio.h>
#include <dos.h>
#include <string.h>
#include <windows.h>
#include "mylib.h"
#include <stack>
#include <map>

using namespace std;
const int MAXLIST =2000;

const int so_item = 6;
const int dong =5;
const int cot = 20 ;
const int Up = 72; // Extended code 
const int Down = 80;

char thucdon [so_item][50] = {"1. Nhap danh sach sinh vien  ",
			                  "2. Xoa sinh vien theo ma so        ",
			                  "3. Tim kiem sinh vien theo ma so",
			                  "4. Liet ke DS tang dan theo ma so    ",
			                  "5. Liet ke DS tang dan theo ten   ",
							  "6. Ket thuc chuong trinh    "};

struct Sinhvien {
  int maso;   char ho [51];  char ten[11];
};

 struct node {
  Sinhvien sv;
  node *lk1, *lk2;  // lk1 qu?n lý th? t? maso tang d?n, lk2 qu?n lý th? t? tên tang d?n
};
typedef node *PTR;



void Normal () {
	SetColor(15); // white 
	SetBGColor(0);// black
}
void HighLight () {
	SetColor(15);
	SetBGColor(1); // blue
}

int MenuDong(char td [so_item][50]){

  Normal(); system("cls");
  int chon =0;
  int i; 
  for ( i=0; i< so_item ; i++)
  { gotoxy(cot, dong +i);
    cout << td[i];
  }
  HighLight();
  gotoxy(cot,dong+chon);
  cout << td[chon];
  char kytu;
do {
  kytu = getch();
  if (kytu==0) kytu = getch();
  switch (kytu) {
    case Up :if (chon >0)
  			  {
  		        Normal(); 
              	gotoxy(cot,dong+chon);
              	cout << td[chon];
              	chon --;
              	HighLight();
              	gotoxy(cot,dong+chon);
              	cout << td[chon];
  				
  			  }
  			  break;
  	case Down :if (chon <so_item-1)
  			  {
  		        Normal();
              	gotoxy(cot,dong+chon);
              	cout << td[chon];
              	chon ++;
              	HighLight();
              	gotoxy(cot,dong+chon);
              	cout << td[chon];
  				
  			  }
  			  break;
  	case Enter : return chon+1;
  } // end switch
  }while(1);
}

void BaoLoi (char *s){
  int x=wherex() , y=wherey();
  gotoxy (10,24);
  cout <<s;
  Sleep(2000);
  gotoxy(10,24);
  clreol();
  gotoxy(x,y);
}
void NhapChuoi (char *tieude, char *S) {
	cout << tieude ; 
	int x=wherex(); gotoxy(x, wherey()+1);  fflush(stdin);
    do {
	  gotoxy(x, wherey()-1);
	  gets(S); 
    }
    while (strcmp(S,"")==0)  ;	
}
int Search(PTR &head, int x) {
  PTR p = head;
  while (p) {
  	if (p->sv.maso == x) return 0;
  	p = p->lk1;
  }
  return -1;
}
PTR CreateNode(Sinhvien sv) {
    PTR p = new node;
    p->sv = sv;
    p->lk1 = NULL;
    p->lk2 = NULL;
    return p;
}
void InsertTheoMaSo(PTR &head,PTR p) {
	if (!head || p->sv.maso < head->sv.maso) {
		p->lk1 = head;
		head = p;
		return;
	}
	PTR prev = NULL , cur = head;
	while (cur && cur->sv.maso < p->sv.maso) {
		prev = cur;
		cur = cur->lk1;
	}
	p->lk1 = cur;
	prev->lk1 = p;		
}
void InsertTheoTen(PTR &head,PTR p) {
	if (!head || strcmp(p->sv.ten,head->sv.ten) < 0) {
		p->lk2 = head;
		head = p;
		return;
	}
	PTR prev = NULL , cur = head;
	while (cur && strcmp(cur->sv.ten,p->sv.ten) < 0) {
		prev = cur;
		cur = cur->lk2;
	}
	p->lk2 = cur;
	prev->lk2 = p;
}
void NhapDSSV(PTR &headM,PTR &headT) {
	Sinhvien sv;
	while (true) {
		cout << "Nhap ma so (<=0 de ket thuc): ";
		cin>>sv.maso;
		if (sv.maso <= 0) break;
		cin.ignore();
		if (Search(headM,sv.maso) == 0) {
			BaoLoi("Ma sinh vien bi trung");
			continue;
		}
		NhapChuoi("Nhap ho : ",sv.ho);
		NhapChuoi("Nhap ten : ",sv.ten);
		PTR p = CreateNode(sv);
		InsertTheoMaSo(headM,p);
		InsertTheoTen(headT,p);
	}
}

bool XoaSVTheoMaso(PTR &headM,PTR &headT,int maso) {
	PTR curM = headM,prevM = NULL;
	while (curM && curM->sv.maso != maso ) {
		prevM = curM;
		curM = curM->lk1;
	}
	if (!curM) return false;
	if (!prevM) {
		headM = curM->lk1;
	} else prevM->lk1 = curM->lk1;
	
	PTR curT = headT,prevT = NULL;
	while (curT && curT->sv.maso != maso) {
		prevT = curT;
		curT = curT->lk2;
	}
	if (!prevT) {
		headT = curT->lk2;
	} else prevT->lk2 = curT->lk2;
	
	delete curM;
}
PTR TimSV(PTR headM, int maso) {
    PTR cur = headM;
    while (cur) {
        if (cur->sv.maso == maso) return cur;
        else if (cur->sv.maso > maso) return NULL;
        cur = cur->lk1;
    }
    return NULL;
}
void LietKeMaSoTang(PTR headM) {
	if (headM != NULL) {
	cout<<"Danh sach sinh vien tang dan theo ma so : \n";
	PTR p = headM;
	while (p != NULL) {
		cout<<p->sv.maso<<"     "<<p->sv.ho<<"     "<<p->sv.ten<<"\n";
		p=p->lk1;
	}
	getch();
	}	else BaoLoi("Danh sach rong !");
}
void LietKeTenTang(PTR headT) {
	if (headT != NULL) {
	cout<<"Danh sach sinh vien tang dan theo ma so : \n";
	PTR p = headT;
	while (p != NULL) {
		cout<<p->sv.maso<<"     "<<p->sv.ho<<"     "<<p->sv.ten<<"\n";
		p=p->lk2;
	}
	getch();
	} else BaoLoi("Danh sach rong !");
}
int main() { 
system ("cls");
  char filename[80]="D:\\DSSV.TXT";
  char ten[20]; 
  int chon;  
  PTR headM = NULL;PTR headT = NULL;
  int maso; Sinhvien sv; 
  do
  {
    chon = MenuDong (thucdon); Normal();
    system ("cls");
    switch (chon ){
    case 1: {
    	system ("cls");
    	NhapDSSV(headM,headT);
		break;
	}
    case 2: {
    	system ("cls");
    	cout<<"Nhap ma so sinh vien can xoa : ";cin>>maso;
    	if (XoaSVTheoMaso(headM,headT,maso)) {
    		BaoLoi("Xoa sinh vien thanh cong ! \n");
		} else BaoLoi("Khong tim thay sinh vien ! \n");
		break;
	}
    case 3: {
    	system ("cls");
    	cout<<"Nhap ma so sinh vien can tim : ";cin>>maso;
		PTR p = TimSV(headM,maso);
    	if (p != NULL) {
    		cout<<p->sv.maso<<"     "<<p->sv.ho<<"     "<<p->sv.ten<<"\n";
    		getch();
		} else BaoLoi("Khong tim thay sinh vien !");
		break;
	}
	case 4: { 
	    LietKeMaSoTang(headM);
	    break;
	    }; 
	case 5: {
		LietKeTenTang(headT);
		break;	
	};
    case so_item : { BaoLoi("Ket thuc chuong trinh"); return 0;}
   }
  } while (true);
  return 0;
  }
