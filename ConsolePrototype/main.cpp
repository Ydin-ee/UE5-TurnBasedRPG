#include <iostream>
#include <string>
#include <utility>

class Unit {
private:
	std::string name;
	int MaxHP;
	int HP;
	int Atk;
	int Def;
	int Spd;
public:
	Unit(std::string inName, int MHP, int ak, int df, int sd) : name(inName), MaxHP(MHP), HP(MHP),
		Atk(ak), Def(df), Spd(sd) {
	}
	
	int getSPD() const { return Spd; }
	void PrintStatus()
	{
		std::cout << "이름은: " << name << "\n";
		std::cout << "HP " << HP << "/" << MaxHP << "\n";
		std::cout << "공격력 = " << Atk << "\n";
		std::cout << "방어력 = " << Def << "\n";
		std::cout << "속도 = " << Spd << "\n\n";
	}

	void TakeDamage(int d)
	{
		int rd = d - Def;
		if (rd < 1) rd = 1;
		HP -= rd;
		if (HP < 0) HP = 0;
	}
	
	bool IsDead()
	{
		if (HP == 0)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	void Attack(Unit& target)
	{
		std::cout << name << "의 공격!" << "\n";
		target.TakeDamage(Atk);
	}
};



int main()
{
	Unit mainC("주인공", 50, 10, 10, 10);
	Unit smile("슬라임", 20, 5, 5, 5);
	mainC.PrintStatus();
	smile.PrintStatus();
	int a = mainC.getSPD();
	int b = smile.getSPD();
	
	Unit* atk = &mainC;
	Unit* def = &smile;
	if(b>a)
	{
		std::swap(atk, def);
	}

	while (true)
	{
		atk->Attack(*def);
		def->PrintStatus();
		if (def->IsDead())
		{
			if (def == &smile)
			{
				std::cout << "승리" << "\n";
			}
			else std::cout << "패배" << "\n";
			break;
		}
		std::swap(atk, def);
	}
	return 0;
}

/*
Unit
  멤버: 이름, MaxHP, HP, 공격력, 방어력, 속도
  함수: Attack(대상), TakeDamage(데미지), IsDead(), PrintStatus()

main
  1. 주인공, 몬스터 생성
  2. 속도 비교로 선공 결정 (같으면 주인공 우선)
  3. 반복: 공격자 → 대상 공격 → 상태 출력 → 대상이 죽었으면 종료 → 공격자·대상 교대
  4. 승패 출력
*/


