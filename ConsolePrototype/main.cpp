#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <algorithm>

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
	std::vector<Unit> Player;
	std::vector<Unit> Enemy;
	std::vector<Unit*> TurnOrder;
	Player.emplace_back("주인공", 50, 10, 10, 10, true);
	Player.emplace_back("동료1", 50, 8, 15, 7, true);
	Player.emplace_back("동료2", 45, 8, 7, 20, true);
	Enemy.emplace_back("슬라임1", 17, 7, 7, 7, false);
	Enemy.emplace_back("슬라임2", 20, 8, 5, 5, false);
	Enemy.emplace_back("슬라임3", 18, 6, 6, 6, false);

	for (const auto& U : Player)
	{
		U.PrintStatus();
	}
	for (const auto& U : Enemy)
	{
		U.PrintStatus();
	}

	for (auto& u : Player)
	{
		TurnOrder.push_back(&u);
	}
	for (auto& u : Enemy)
	{
		TurnOrder.push_back(&u);
	}

	Enemy[0].TakeDamage(50);
	std::cout << "라운드 시작!\n";
	for (int i = 1; i <= 3; i++)
	{
		std::stable_sort(TurnOrder.begin(), TurnOrder.end(), [](const Unit* a, const Unit* b) { return a->getSPD() > b->getSPD(); });
		std::cout << i << "라운드\n";
		for (auto& u : TurnOrder)
		{
			if (u->IsDead()) continue;
			std::cout << u->getName() << " | ";
		}
		std::cout << "\n";
	}


	/*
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
	}*/
	return 0;
}