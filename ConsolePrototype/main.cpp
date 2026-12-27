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
	bool isPlayer;
public:
	Unit(std::string inName, int MHP, int ak, int df, int sd, bool pl) : name(inName), MaxHP(MHP), HP(MHP),
		Atk(ak), Def(df), Spd(sd), isPlayer(pl) {
	}
	
	int getSPD() const { return Spd; }
	bool IsPlayer() const { return isPlayer; }
	const std::string& getName() const { return name; }

	void PrintStatus() const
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
	
	bool IsDead() const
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
	Unit mainC("주인공", 50, 10, 10, 10, true);
	Unit smile("슬라임", 20, 5, 5, 5, false);
	mainC.PrintStatus();
	smile.PrintStatus();
	int a = mainC.getSPD();
	int b = smile.getSPD();

	std::cout << mainC.getName() << "은 " << mainC.IsPlayer() << "팀\n";
	std::cout << smile.getName() << "은 " << smile.IsPlayer() << "팀\n";

	Unit* atk = &mainC;
	Unit* def = &smile;
	if(b>a)
	{
		std::swap(atk, def);
	}
	/*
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
	}*/
	return 0;
}