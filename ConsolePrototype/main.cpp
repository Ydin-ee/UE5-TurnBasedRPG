#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <algorithm>
#include <random>

class Skill;
class Unit {
private:
	std::string name;
	int MaxHP;
	int HP;
	int Atk;
	int Def;
	int Spd;
	bool isPlayer;
	Skill* skill = nullptr;
public:
	Unit(std::string inName, int MHP, int ak, int df, int sd, bool pl) : name(inName), MaxHP(MHP), HP(MHP),
		Atk(ak), Def(df), Spd(sd), isPlayer(pl) {
	}

	int getSPD() const { return Spd; }
	bool IsPlayer() const { return isPlayer; }
	const std::string& getName() const { return name; }
	int getATK() const { return Atk; }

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

	void SetSkill(Skill* s) { skill = s; }
	Skill* GetSkill() const { return skill; }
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

enum class Targeting
{
	OneEnemy,
	AllEnemy,
	OnePlayer
};

class Skill {
protected:
	std::string skillname;
	int basic_cooldown;
	int cooldown;
	Targeting target;
public:
	Skill(std::string skname, int bscd, Targeting tg) : skillname(skname), basic_cooldown(bscd),
		cooldown(0), target(tg) {}

	bool IsCooldown() const
	{
		if (cooldown == 0)
		{
			return false;
		}
		else
			return true;
	};

	void StartCooldown()
	{
		cooldown = basic_cooldown + 1;
	};

	void PressTurn()
	{
		if (cooldown > 0) cooldown--;
	}

	std::string getSkillName() const { return skillname; }

	int getCooldown() const { return cooldown; }

	Targeting getTarget() const { return target; }

	virtual void Use(const Unit& caster, const std::vector<Unit*>& targets) = 0;
	virtual ~Skill() = default;
};

class StrikeSkill : public Skill
{
public:
	StrikeSkill() : Skill("강타", 2, Targeting::OneEnemy) {}
	void Use(const Unit& caster, const std::vector<Unit*>& targets) override
	{
		for (auto& e : targets)
		{
			e->TakeDamage(caster.getATK() * 3/2);
		}
	}
};

class AllStrikeSkill : public Skill
{
public:
	AllStrikeSkill() : Skill("전체 강타", 2, Targeting::AllEnemy) {}
	void Use(const Unit& caster, const std::vector<Unit*>& targets) override
	{
		for (auto& e : targets)
		{
			e->TakeDamage(caster.getATK());
		}
	}
};

int SelectTarget(const std::vector<Unit*>& targets)
{
	int ch;
	for (int j = 0; j < targets.size(); j++)
	{
		std::cout << j << ". " << targets[j]->getName() << "\n";
	}
	std::cout << targets.size() << ". 뒤로" << "\n";

	while (true)
	{
		std::cin >> ch;
		if (ch < 0 || ch > targets.size())
		{
			std::cout << "다시 입력해주세요\n";
		}
		else if (ch == targets.size())
		{
			return -1;
		}
		else return ch;
	}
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

	StrikeSkill Strike;
	Player[0].SetSkill(&Strike);
	AllStrikeSkill AllStrike;
	Player[1].SetSkill(&AllStrike);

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
				while (true)
				{
					int choice;
					std::cout << "0. 기본 공격, 1. 스킬 사용\n";
					std::cin >> choice;
					if (choice == 0)
					{
						std::cout << "공격할 상대를 고르세요\n";
						int choice0 = SelectTarget(aliveAllies);
						if (choice0 == -1)
							continue;
						std::cout << aliveAllies[choice0]->getName() << "을(를) 향한";
						u->Attack(*aliveAllies[choice0]);
						std::cout << "\n\n";
						break;
					}
					else if (choice == 1)
					{
						Skill* s = u->GetSkill();
						if (s == nullptr) continue;
						if (s->IsCooldown())
						{
							std::cout << s->getCooldown() << "\n";
							continue;
						}

						std::vector<Unit*> skillTarget;
						if (s->getTarget() == Targeting::OneEnemy)
						{
							int choice1 = SelectTarget(aliveAllies);
							if (choice1 == -1)
								continue;
							skillTarget.push_back(aliveAllies[choice1]);
						}
						else if (s->getTarget() == Targeting::AllEnemy)
						{
							skillTarget = aliveAllies;
						}
						s->Use(*u, skillTarget);
						s->StartCooldown();
						break;
					}
					else
						std::cout << "잘못된 입력입니다.\n";
				}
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
		for (auto& p : Player)
		{
			Skill* s = p.GetSkill();
			if (s != nullptr)
				s->PressTurn();
		}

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