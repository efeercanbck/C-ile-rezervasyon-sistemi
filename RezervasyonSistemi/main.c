#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <string.h>


struct kullanici
{
	char ad[50];
	int sifre;	
};

struct rezervasyonfisi
{
	char ad[50];
	int sirano;
	int katno;
	int kisininicerideolmasi;
};
//[KAT][SIRA_NO]
int masa_no[5][6]={0};

int girisgerisayimbaslat(struct rezervasyonfisi yenifis)
{
	int dakika =1;//30 olacak
	int saniye =0;
	int durdurma_karari=0;
	while (dakika >=0 && saniye >=0)
	{
		system("cls");
		printf("Geri Sayim: %02d.%02d\n",dakika,saniye);
		if (dakika == 0 && saniye == 0)
			break;
		Sleep(1000);
		saniye--;
		if (saniye<0)
		{
			dakika--;
			saniye=59;
			if(dakika>=0)
			{
				system("cls");
				printf("Geri sayim: %02d.%02d\n",dakika,saniye);
				printf("\n---%02d.Dakika baslangici---\n",dakika);
				printf("Turnikeye kart basildi mi ? EVET(1) HAYIR(0):");
				if (scanf("%d",&durdurma_karari) != 1)
				{
					durdurma_karari=0;
					printf("Geçersiz girdi.\n");
				}
				if (durdurma_karari == 1)
				{
					printf("Kisi turnikeye kart basmistir\n");
					Sleep(2000);
					break;
				}
				else 
				{
					printf("Devam ediliyor...\n");
					Sleep(1000);
				}
			}
		}
	}
	system("cls");
	if (durdurma_karari == 1)
	{
		printf("Hosgeldiniz sayin %s \n",yenifis.ad);
		Sleep(2000);
		return 1;//kisinin iceride olmasý
	}
	else 
	{
		printf("Kisi belirtilen surede turnikeye kart basmamistir\n");
		Sleep(2000);
		return 0;//kisinin iceride olmamasý
	}
}

int cikisgerisayimbaslat(struct rezervasyonfisi yenifis)
{
	int dakika=1;//15 olucak
	int saniye=0;
	int durdurma_karari=0;
	while(dakika >= 0 && saniye >=0)
	{
		system("cls");
		printf("Geri Sayim: %02d.%02d\n",dakika,saniye);
		if(dakika == 0 && saniye == 0)
			break;
		Sleep(1000);
		saniye--;
		if (saniye < 0)
		{
			dakika--;
			saniye=59;
			if(dakika>=0)
			{
				system("cls");
				printf("Geri Sayim: %02d.%02d\n",dakika,saniye);
				printf("\n---%02d.Dakika baslangici---\n",dakika);
				printf("Turnikeye kart basildi mi ? EVET(1) HAYIR(0): ");
				if (scanf("%d",&durdurma_karari) != 1)
				{
					durdurma_karari=0;
					printf("Geçersiz girdi.\n");
				}
				if(durdurma_karari == 1)
				{
					printf("Kisi tekrardan iceriye girmistir.");
					Sleep(1000);
					break;
				}
				else
				{
					printf("Devam ediliyor");
					Sleep(1000);
					continue;
				}
			}
		}
	}
	system("cls");
	if (durdurma_karari == 1)
	{
		printf("Hosgeldiniz sayin %s \n",yenifis.ad);
		Sleep(2000);
		return 1;//kisinin iceride olmasý
	}
	else 
	{
		printf("Kisi belirtilen surede turnikeye kart basmamistir\n");
		Sleep(2000);
		return 0;//kisinin iceride olmamasý
	}
}

//Programcýlýðýn birinci kuralý kendini tekrar etme!!!
void temizlik()
{
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}

void entersil(char* metin)
{
	metin[strcspn(metin,"\n")]=0;
}

void sozlesme()
{
	FILE *fp;
	int c;
	fp=fopen("sozlesme.txt","r");
	if (fp == NULL)
	{
		printf("HATA: 'sozlesme.txt' adli dosya bulunamadi!\n");
		printf("Dosyanin '.exe' uzantili dosya ile ayni yerde olmasina dikkat ediniz!");
		return;
	}
	printf("\n-------SOZLESME METNI-------------\n");
	do
	{
		c=getc(fp);
		putchar(c);	
	}while(c != EOF);
	printf("\n---------------------------------\n");
	fclose(fp);
}

struct kullanici uyeol()
{
	struct kullanici yeniuye;
	printf("\n---------------------\n");
	printf("Lutfen kullanici adinizi belirleyiniz: ");
	//int c;
	//while ((c = getchar()) != '\n' && c != EOF);
	//yukarýdaki yerine
	/*Bunu kullan!!!*/temizlik(); 
	fgets(yeniuye.ad,50,stdin);
	// bunun yerine (yeniuye.ad[strcspn(yeniuye.ad,"\n")] = 0;)
	/*Bunu kullan!!!*/entersil(yeniuye.ad); 
	printf("Lutfen sifrenizi belirleyiniz: ");
	scanf("%d",&yeniuye.sifre);
	return yeniuye;
}

void girisyap(struct kullanici aktifuye)
{
	struct kullanici girenuye;
	printf("\n---------------------\n");
	do{
		printf("Lutfen kullanici adinizi giriniz: ");
		temizlik();
		fgets(girenuye.ad,50,stdin);
		entersil(girenuye.ad); 
		printf("Lutfen sifrenizi giriniz: ");
		scanf("%d",&girenuye.sifre);
		if (girenuye.sifre == aktifuye.sifre)
			printf("\n\nBasariyla giris yaptiniz Sayin %s\n",aktifuye.ad);
		else
			printf("Kullanici adi veya sifre HATALI!\n");
	}while(girenuye.sifre != aktifuye.sifre);
}

struct rezervasyonfisi kutuphane(struct rezervasyonfisi yenifis)
{
	while (1)
	{
		printf("Sayin %s kutuphanemize hosgeldiniz...\n",yenifis.ad);
		printf("Lutfen kutuphaneden cikis yapmak icin turnikeye kart basiniz.\n");
		Sleep(1000);
		int durum;
		do
		{
			durum=2;
			printf("Cikis icin turnikeye kart basildi mi ?\n(1)EVET (2)HAYIR\nSecim: ");
			scanf("%d",&durum);
		}while(durum == 2);
		printf("Kisi cikis yapti\n");
		yenifis.kisininicerideolmasi=cikisgerisayimbaslat(yenifis);
		if (yenifis.kisininicerideolmasi == 1)
			continue;
		else
			break;
	}
	return yenifis;
}

struct rezervasyonfisi rezervasyon(struct kullanici aktifuye)
{
	struct rezervasyonfisi yenifis;
	int i=0;
	int y=0;
	strcpy(yenifis.ad,aktifuye.ad);
	printf("\n----------------------------\n");
	printf("Sayin %s rezervasyon olusturma isleminiz baslamistir\n",yenifis.ad);
	printf("\n");
	for(i=0;i<5;i++)
	{
		printf("-----%d.KAT-----\n",i+1);
		for(y=0;y<6;y++)
		{
			if(masa_no[i][y]==0)
				printf("[%d-BOS]",y+1);
			else
				printf("[X-DOLU]");
		}
		printf("\n\n");
	}
	while(1)
	{
		printf("\nLutfen rezervasyon yaptirmak istediginiz kati seciniz: ");
		scanf("%d",&yenifis.katno);
		if (yenifis.katno > 5 || yenifis.katno < 0)
		{
		
			printf("\nLutfen kat numaraniz 5 ile 1 arasinda olsun\n");
			continue;
		}
		else
		{
			while(1)
			{
				printf("\nLutfen rezervasyon yapmak istediginiz masayi seciniz: ");
				scanf("%d",&yenifis.sirano);
				if (yenifis.sirano > 6 || yenifis.sirano < 0)
				{
					
					printf("\nLutfen sececeginiz masa numarasi 1 ile 6 arasinda olsun\n");
					continue;
				}
				else
				{
					masa_no[yenifis.katno-1][yenifis.sirano-1]=1;
					break;
				}
			}
			break;
		}
	}
	printf("Sayin %s, kutuphanenin %d.katinda %d.masa adiniza ayrilmistir\n",yenifis.ad,yenifis.katno,yenifis.sirano);
	printf("Lutfen 30 dakika icerisinde turnikeye kart basiniz yoksa rezervasyonunuz iptal edilecektir!!\n");
	Sleep(4000);
	yenifis.kisininicerideolmasi = girisgerisayimbaslat(yenifis);
	return yenifis;
}

void menu(struct kullanici aktifuye)//Admin sistemi yapýlacaksa yenifisi burdan çek
{
	int secim=0;
	while (1)
	{
		struct rezervasyonfisi yenifis;
		printf("\nSayin %s lutfen secim yapiniz\n\n",aktifuye.ad);
		printf("(1)Rezervasyon Olustur\n(2)Sozlesme Metni\n(3)Cikis Yap\nSecim: ");
		scanf("%d",&secim);
		if (secim == 1)
		{
			yenifis=rezervasyon(aktifuye);
			if (yenifis.kisininicerideolmasi == 1)
			{
				yenifis=kutuphane(yenifis);
				printf("Kisinin adi: %s |Kisinin Oldugu Kat numarasi: %d | Kisinin masa numarasi: %d | Kisinin iceride olma durumu: %d\n",yenifis.ad,yenifis.katno,yenifis.sirano,yenifis.kisininicerideolmasi);
				masa_no[yenifis.katno-1][yenifis.sirano-1]=0;
				strcpy(yenifis.ad, "");
				yenifis.katno=0;
				yenifis.sirano=0;
				printf("Kisi kutuphaneden ayrildigi icin rezervasyonu iptal edildi.\n");
			}
			else//Rezervasyonu iptal et
			{
				masa_no[yenifis.katno-1][yenifis.sirano-1]=0;
				strcpy(yenifis.ad, "");
				yenifis.katno=0;
				yenifis.sirano=0;
				yenifis.kisininicerideolmasi=0;
				printf("Kisi iceri girmediginden dolayi rezervasyonu iptal edildi.\n");
				//memset diye bir komut varmýþ bu komut ile struct yapýsýnýn içerisindeki herþeyi 0 a eþitleyebiliyormuþsun aklýnda kalsýn
			}
			continue;
		}
		else if (secim == 2)
		{
			sozlesme();
			continue;
		}
		else if (secim == 3)
			break;
		else 
		{
			printf("Gecersiz girdi!!\n");
		}
	}
}

void baslangicmenu()
{
	int secim=0;
	struct kullanici aktifuye;
	printf("------HOSGELDINIZ--------\n");
	while(1)
	{
		printf("\n(1)Uye ol\n(2)Giris Yap\n(3)Sistemi Kapat\nSecim: ");
		scanf("%d",&secim);
		if(secim ==1)
		{
			aktifuye=uyeol();
			printf("\n--------------");
			printf("\nSayin %s uyeliginiz baslamistir\n\n",aktifuye.ad);
			continue;
		}
		else if(secim==2)
		{
			girisyap(aktifuye);
			printf("\n------------------------\n");
			menu(aktifuye);
			printf("-----------------------\n");
			printf("Panelden cikis yaptiniz\n");
			continue;
		}
		else if (secim==3)
			break;
		else
			printf("Gecersiz girdi");
	}
}

int main()
{
	baslangicmenu();
	printf("\nIyi gunler dileriz...\n");	
	return 0;
}
