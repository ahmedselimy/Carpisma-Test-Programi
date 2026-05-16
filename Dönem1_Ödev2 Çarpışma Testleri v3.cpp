/****************************************************************************
**			     		SAKARYA ÜNİVERSİTESİ
**			    BİLGİSAYAR VE BİLİŞİM BİLİMLERİ FAKÜLTESİ
**				    BİLGİSAYAR MÜHENDİSLİĞİ BÖLÜMÜ
**				      PROGRAMLAMAYA GİRİŞİ DERSİ
**
**				ÖDEV NUMARASI…...: 2
**				ÖĞRENCİ ADI...............: AHMED SELİM YILMAZ
**				ÖĞRENCİ NUMARASI.: B251210005
**				DERS GRUBU…………: A GRUBU
****************************************************************************/

// Gerekli kütüphaneler
#include <iostream>  // Giriş çıkış işlemleri
#include <cmath>     // Matematiksel işlemler
#include <string>    // String işlemleri
#include <clocale>   // Türkçe karakter desteği (setlocale)
#include <cstdlib>   // rand ve srand için
#include <ctime>     // time fonksiyonu için
#include <utility>   // std::pair için
#include <tuple>     // std::tuple için
#include <iomanip>   // Çıktı düzenleme (setprecision) için

using namespace std;

// Pi sayısı sabiti
const double PI = 3.14159265358979323846;

// Rastgele sayı üreten yardımcı fonksiyon
double rastgeleSayi(double min, double max)
{
	return min + (rand() / (double)RAND_MAX) * (max - min);
}

//-------------------------------------------------------------------------
// TEMEL NOKTA SINIFLARI
//-------------------------------------------------------------------------

class N2b
{
public:
	double x, y;

	N2b(double x_konum = 0, double y_konum = 0) : x(x_konum), y(y_konum) {}

	// Operatör aşırı yükleme (+)
	N2b operator+(const N2b& diger) const
	{
		return N2b(x + diger.x, y + diger.y);
	}
};

class N3b : public N2b
{
public:
	double z;

	N3b(double x_konum = 0, double y_konum = 0, double z_konum = 0) : N2b(x_konum, y_konum), z(z_konum) {}

	// Operatör aşırı yükleme (+)
	N3b operator+(const N3b& diger) const
	{
		return N3b(x + diger.x, y + diger.y, z + diger.z);
	}
};

//-------------------------------------------------------------------------
// GEOMETRİK ŞEKİL SINIFLARI
//-------------------------------------------------------------------------

class Geo2D
{
public:
	N2b merkez;

	Geo2D(double x_konum = 0, double y_konum = 0) : merkez(x_konum, y_konum) {}
};

class Geo3D
{
public:
	N3b merkez;

	Geo3D(double x_konum = 0, double y_konum = 0, double z_konum = 0) : merkez(x_konum, y_konum, z_konum) {}
};

class Kare : public Geo2D
{
public:
	double kenar;

	Kare(double x, double y, double k) : Geo2D(x, y), kenar(k) {}
};

class Dikdortgen : public Geo2D
{
public:
	double genislik, yukseklik;

	Dikdortgen(double x, double y, double g, double yk) : Geo2D(x, y), genislik(g), yukseklik(yk) {}
};

class Cember : public Geo2D
{
public:
	double yaricap;

	Cember(double x, double y, double r) : Geo2D(x, y), yaricap(r) {}
};

class Kure : public Geo3D
{
public:
	double yaricap;

	Kure(double x, double y, double z, double r) : Geo3D(x, y, z), yaricap(r) {}
};

class Silindir : public Geo3D
{
public:
	double yaricap, yukseklik;

	Silindir(double x, double y, double z, double r, double h) : Geo3D(x, y, z), yaricap(r), yukseklik(h) {}
};

//-------------------------------------------------------------------------
// KOORDİNAT DÖNÜŞÜM SINIFI
//-------------------------------------------------------------------------

class KordinatDonusum
{
public:
	// 2B: Kutupsal -> Kartezyen (Dikdörtgensel)
	static N2b KutupsalToDikdortgensel(double r, double theta)
	{
		double radyan = theta * PI / 180.0;
		double x = r * cos(radyan);
		double y = r * sin(radyan);
		return N2b(x, y);
	}

	// 2B: Kartezyen -> Kutupsal
	static pair<double, double> DikdortgenselToKutupsal(const N2b& nokta)
	{
		double r = sqrt(nokta.x * nokta.x + nokta.y * nokta.y);
		double theta = atan2(nokta.y, nokta.x) * 180.0 / PI;
		return make_pair(r, theta);
	}

	// 3B: Silindirik -> Kartezyen
	static N3b SilindirikToKartezyen(double rho, double phi, double z)
	{
		double phiRadyan = phi * PI / 180.0;
		double x = rho * cos(phiRadyan);
		double y = rho * sin(phiRadyan);
		return N3b(x, y, z);
	}

	// 3B: Kartezyen -> Silindirik
	static tuple<double, double, double> KartezyenToSilindirik(const N3b& nokta)
	{
		double rho = sqrt(nokta.x * nokta.x + nokta.y * nokta.y); // XY düzlemindeki yariçap
		double phi = atan2(nokta.y, nokta.x) * 180.0 / PI;        // Açı
		double z = nokta.z;                                       // Z yüksekliği
		return make_tuple(rho, phi, z);
	}
};

//-------------------------------------------------------------------------
// ÇARPIŞMA KONTROL SINIFLARI
//-------------------------------------------------------------------------

class Carpismalar
{
public:
	// Kare - Kare Çarpışma
	static bool KareKareCarpisma(const Kare& k1, const Kare& k2)
	{
		bool carpisma_x = abs(k1.merkez.x - k2.merkez.x) <= (k1.kenar / 2.0 + k2.kenar / 2.0);
		bool carpisma_y = abs(k1.merkez.y - k2.merkez.y) <= (k1.kenar / 2.0 + k2.kenar / 2.0);
		return carpisma_x && carpisma_y;
	}

	// Dikdörtgen - Dikdörtgen Çarpışma
	static bool DikdortgenDikdortgenCarpisma(const Dikdortgen& d1, const Dikdortgen& d2)
	{
		bool carpisma_x = abs(d1.merkez.x - d2.merkez.x) <= (d1.genislik / 2.0 + d2.genislik / 2.0);
		bool carpisma_y = abs(d1.merkez.y - d2.merkez.y) <= (d1.yukseklik / 2.0 + d2.yukseklik / 2.0);
		return carpisma_x && carpisma_y;
	}

	// Çember - Çember Çarpışma
	static bool CemberCemberCarpisma(const Cember& c1, const Cember& c2)
	{
		double uzaklik = sqrt(pow(c1.merkez.x - c2.merkez.x, 2) + pow(c1.merkez.y - c2.merkez.y, 2));

		if (uzaklik <= (c1.yaricap + c2.yaricap))
		{
			return true;
		}
		return false;
	}

	// Dikdörtgen - Çember Çarpışma
	static bool DikdortgenCemberCarpisma(const Dikdortgen& d, const Cember& c)
	{
		// Dikdörtgenin merkezine göre çemberin en yakın noktasını bulma (Clamp)
		double en_yakin_x = max(d.merkez.x - d.genislik / 2.0, min(c.merkez.x, d.merkez.x + d.genislik / 2.0));
		double en_yakin_y = max(d.merkez.y - d.yukseklik / 2.0, min(c.merkez.y, d.merkez.y + d.yukseklik / 2.0));

		double uzaklik_x = c.merkez.x - en_yakin_x;
		double uzaklik_y = c.merkez.y - en_yakin_y;

		double uzaklik_karesi = (uzaklik_x * uzaklik_x) + (uzaklik_y * uzaklik_y);

		return uzaklik_karesi <= (c.yaricap * c.yaricap);
	}

	// Küre - Küre Çarpışma
	static bool KureKureCarpisma(const Kure& k1, const Kure& k2)
	{
		double fark_x = k1.merkez.x - k2.merkez.x;
		double fark_y = k1.merkez.y - k2.merkez.y;
		double fark_z = k1.merkez.z - k2.merkez.z;

		double uzaklik = sqrt(fark_x * fark_x + fark_y * fark_y + fark_z * fark_z);

		if (uzaklik <= (k1.yaricap + k2.yaricap))
		{
			return true;
		}
		return false;
	}

	// Silindir - Silindir Çarpışma
	static bool SilindirSilindirCarpisma(const Silindir& s1, const Silindir& s2)
	{
		double fark_x = s1.merkez.x - s2.merkez.x;
		double fark_y = s1.merkez.y - s2.merkez.y;

		double yatay_uzaklik = sqrt(fark_x * fark_x + fark_y * fark_y);

		bool yatay_carpisma = yatay_uzaklik <= (s1.yaricap + s2.yaricap);
		bool dikey_carpisma = abs(s1.merkez.z - s2.merkez.z) <= (s1.yukseklik / 2.0 + s2.yukseklik / 2.0);

		return yatay_carpisma && dikey_carpisma;
	}
};

//-------------------------------------------------------------------------
// YARDIMCI FONKSİYONLAR VE ANA FONKSİYON
//-------------------------------------------------------------------------

void sonucYazdir(string testAdi, bool sonuc)
{
	cout << left << setw(40) << testAdi << ": ";
	if (sonuc)
		cout << "CARPISMA VAR!" << endl;
	else
		cout << "Carpisma Yok." << endl;
}

int main()
{
	setlocale(LC_ALL, "Turkish");
	srand(static_cast<unsigned int>(time(0))); // Rastgelelik çekirdeği

	// Sayı formatını ayarla (virgülden sonra 2 basamak)
	cout << fixed << setprecision(2);

	cout << "============================================" << endl;
	cout << "         GEOMETRIK CARPISMA TESTLERI        " << endl;
	cout << "============================================" << endl << endl;

	// 1. Nesnelerin Rastgele Oluşturulması
	Kare k1(rastgeleSayi(-10, 10), rastgeleSayi(-10, 10), rastgeleSayi(5, 15));
	Kare k2(rastgeleSayi(-10, 10), rastgeleSayi(-10, 10), rastgeleSayi(5, 15));

	Dikdortgen d1(rastgeleSayi(-20, 20), rastgeleSayi(-20, 20), 20, 10);
	Dikdortgen d2(rastgeleSayi(-20, 20), rastgeleSayi(-20, 20), 20, 10);

	Cember c1(0, 0, 10);
	Cember c2(rastgeleSayi(0, 15), 0, 5);

	Kure ku1(0, 0, 0, 10);
	Kure ku2(rastgeleSayi(-15, 15), rastgeleSayi(-15, 15), rastgeleSayi(-15, 15), 5);

	Silindir s1(0, 0, 0, 5, 20);
	Silindir s2(rastgeleSayi(-10, 10), rastgeleSayi(-10, 10), rastgeleSayi(-10, 10), 5, 20);

	// 2. Çarpışma Testlerinin Yapılması
	sonucYazdir("1. Kare-Kare", Carpismalar::KareKareCarpisma(k1, k2));
	sonucYazdir("2. Dikdortgen-Dikdortgen", Carpismalar::DikdortgenDikdortgenCarpisma(d1, d2));
	sonucYazdir("3. Cember-Cember", Carpismalar::CemberCemberCarpisma(c1, c2));
	sonucYazdir("4. Dikdortgen-Cember", Carpismalar::DikdortgenCemberCarpisma(d1, c1));
	sonucYazdir("5. Kure-Kure (3D)", Carpismalar::KureKureCarpisma(ku1, ku2));
	sonucYazdir("6. Silindir-Silindir (3D)", Carpismalar::SilindirSilindirCarpisma(s1, s2));

	cout << endl;
	cout << "============================================" << endl;
	cout << "         KOORDINAT DONUSUM TESTLERI         " << endl;
	cout << "============================================" << endl << endl;

	// 3. Dönüşüm Testlerinin Yapılması

	// Kutupsal -> Dikdörtgensel
	N2b n1 = KordinatDonusum::KutupsalToDikdortgensel(10, 45);
	cout << "Kutupsal(r=10, aci=45) -> Kartezyen: x=" << n1.x << ", y=" << n1.y << endl;

	// Dikdörtgensel -> Kutupsal
	pair<double, double> kutupsal = KordinatDonusum::DikdortgenselToKutupsal(N2b(7.07, 7.07));
	cout << "Kartezyen(x=7.07, y=7.07) -> Kutupsal: r=" << kutupsal.first << ", aci=" << kutupsal.second << endl;

	// Silindirik -> Kartezyen
	N3b n3 = KordinatDonusum::SilindirikToKartezyen(5, 90, 10);
	cout << "Silindirik(rho=5, phi=90, z=10) -> Kartezyen: x=" << n3.x << ", y=" << n3.y << ", z=" << n3.z << endl;

	// Kartezyen -> Silindirik
	tuple<double, double, double> silindirik = KordinatDonusum::KartezyenToSilindirik(N3b(0, 5, 10));
	cout << "Kartezyen(x=0, y=5, z=10) -> Silindirik: rho=" << get<0>(silindirik)
		<< ", phi=" << get<1>(silindirik)
		<< ", z=" << get<2>(silindirik) << endl;

	return 0;
}