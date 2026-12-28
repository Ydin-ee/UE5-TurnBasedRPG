#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <algorithm>
#include <random>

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
		std::cout << " 공격!";
		target.TakeDamage(Atk);
	}
};

bool IsTeamDead(const std::vector<Unit>& target)
{
	for (const auto& U : target)
	{
		if (U.IsDead() == false)
		{
			return false;
		}
	}
	return true;
}

int main()
{
	std::vector<Unit> Player;
	std::vector<Unit> Enemy;
	std::vector<Unit*> TurnOrder;
	std::vector<Unit*> aliveAllies;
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


	std::random_device rd;
	std::mt19937 gen(rd());

	std::cout << "라운드 시작!\n";
	for (int i = 1; i <= 30; i++)
	{
		std::stable_sort(TurnOrder.begin(), TurnOrder.end(), [](const Unit* a, const Unit* b) { return a->getSPD() > b->getSPD(); });
		std::cout << "\n" << i << "라운드\n";
		for (auto& u : TurnOrder)
		{
			if (u->IsDead()) continue;
			std::cout << u->getName() << " ";

			if (u->IsPlayer() == true)
			{
				aliveAllies.clear();

				for (auto& e : Enemy)
				{
					if (e.IsDead() == false)
					{
						aliveAllies.push_back(&e);
					}
				}

				int choice;
				std::cout << "공격할 상대를 고르세요\n";
				for (int j = 0; j < aliveAllies.size(); j++)
				{
					std::cout << j << ". " << aliveAllies[j]->getName() << "\n";
				}
				while(true)
				{
					std::cin >> choice;
					if (choice < 0 || choice > aliveAllies.size() - 1)
					{
						std::cout << "다시 입력해주세요";
					}
					else break;
				}
				std::cout << aliveAllies[choice]->getName() << "을(를) 향한";
				u->Attack(*aliveAllies[choice]);
				std::cout << "\n\n";
				if (IsTeamDead(Enemy))
				{
					break;
				}
			}

			if (u->IsPlayer() == false)
			{
				aliveAllies.clear();

				for (auto& p : Player)
				{
					if (p.IsDead() == false)
					{
						aliveAllies.push_back(&p);
					}
				}
				std::uniform_int_distribution<int> dice(0, aliveAllies.size() - 1);
				int roll = dice(gen);
				std::cout << aliveAllies[roll]->getName() << "을(를) 향한";
				u->Attack(*aliveAllies[roll]);
				if (IsTeamDead(Player))
				{
					break;
				}
			}
			std::cout << " | ";
		}
		std::cout << "\n";

		if (IsTeamDead(Player))
		{
			std::cout << "플레이어 전멸...\n";
			break;
		}
		if (IsTeamDead(Enemy))
		{
			std::cout << "적 전원 처치!\n";
			break;
		}
	}

	return 0;
}