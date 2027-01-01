#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <algorithm>
#include <random>
#include <limits>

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

	int getMAXHP() const { return MaxHP; }
	int getHP() const { return HP; }
	int getSPD() const { return Spd; }
	int getATK() const { return Atk; }
	const std::string& getName() const { return name; }
	bool IsPlayer() const { return isPlayer; }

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

	void Heal(int h)
	{
		HP = HP + h;
		if (HP > MaxHP) HP = MaxHP;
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
			std::cout << caster.getName() << "의 " << skillname << "! -> " << e->getName() << "\n";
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
		std::cout << caster.getName() << "의 " << skillname << "!" << "\n";
		for (auto& e : targets)
		{
			e->TakeDamage(caster.getATK());
		}
	}
};

class OHealSkill : public Skill
{
public:
	OHealSkill() : Skill("회복", 3, Targeting::OnePlayer) {}
	void Use(const Unit& caster, const std::vector<Unit*>& targets) override
	{
		for (auto& e : targets)
		{
			std::cout << caster.getName() << "의 " << skillname << "! -> " << e->getName() << "\n";
			e->Heal(20);
		}
	}
};

int ReadInt()
{
	int a;
	while (true)
	{
		std::cin >> a;
		if (std::cin.fail())
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "숫자를 입력해주세요\n";
		}
		else
		{
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			return a;
		}
	}
}

int SelectTarget(const std::vector<Unit*>& targets)
{
	int ch;
	for (int j = 0; j < targets.size(); j++)
	{
		std::cout << j << ". " << targets[j]->getName() << " (" << targets[j]->getHP()
			<< "/" <<targets[j]->getMAXHP() << ")" << "\n";
	}
	std::cout << targets.size() << ". 뒤로" << "\n";

	while (true)
	{
		ch = ReadInt();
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

std::vector<Unit*> GetAlive(std::vector<Unit>& team)
{
	std::vector<Unit*> result;
	for (auto& n : team)
	{
		if (n.IsDead() == false) result.push_back(&n);
	}
	return result;
}

Unit* GetLowestHp(std::vector<Unit*> team)
{
	std::stable_sort(team.begin(), team.end(), [](const Unit* a, const Unit* b) { return a->getHP() < b->getHP(); });
	return team[0];
}

Unit* ChooseEnemyTarget(const std::vector<Unit*>& targets, std::mt19937&gen)
{
	std::uniform_int_distribution<int> chanceDice(0, 99);
	int rollRd = chanceDice(gen);
	std::uniform_int_distribution<int> indexdice(0, targets.size()-1);
	int roll = indexdice(gen);
	if (rollRd < 70)
		return GetLowestHp(targets);
	else
		return targets[roll];
}

int main()
{
	std::vector<Unit> Player;
	std::vector<Unit> Enemy;
	std::vector<Unit*> TurnOrder;
	std::vector<Unit*> attackTargets;
	Player.emplace_back("주인공", 50, 10, 10, 10, true);
	Player.emplace_back("동료1", 50, 8, 15, 7, true);
	Player.emplace_back("동료2", 45, 8, 7, 20, true);
	Enemy.emplace_back("슬라임1", 17, 13, 7, 7, false);
	Enemy.emplace_back("슬라임2", 20, 18, 5, 5, false);
	Enemy.emplace_back("슬라임3", 18, 15, 6, 6, false);

	StrikeSkill Strike;
	Player[0].SetSkill(&Strike);
	AllStrikeSkill AllStrike;
	Player[1].SetSkill(&AllStrike);
	OHealSkill OneHeal;
	Player[2].SetSkill(&OneHeal);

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
				attackTargets = GetAlive(Enemy);
				while (true)
				{
					int choice;
					std::cout << "0. 기본 공격, 1. 스킬 사용\n";
					choice = ReadInt();

					if (choice == 0)
					{
						std::cout << "공격할 상대를 고르세요\n";
						int choice0 = SelectTarget(attackTargets);
						if (choice0 == -1)
							continue;
						std::cout << attackTargets[choice0]->getName() << "을(를) 향한";
						u->Attack(*attackTargets[choice0]);
						std::cout << "\n\n";
						break;
					}
					else if (choice == 1)
					{
						Skill* s = u->GetSkill();
						if (s == nullptr)
						{
							std::cout << "스킬이 없습니다.\n";
							continue;
						}
						if (s->IsCooldown())
						{
							std::cout << "쿨다운 중입니다! 남은 턴 수:";
							std::cout << s->getCooldown() << "\n";
							continue;
						}

						std::vector<Unit*> skillTarget;
						if (s->getTarget() == Targeting::OneEnemy)
						{
							int choice1 = SelectTarget(attackTargets);
							if (choice1 == -1)
								continue;
							skillTarget.push_back(attackTargets[choice1]);
						}
						else if (s->getTarget() == Targeting::AllEnemy)
						{
							skillTarget = attackTargets;
						}
						else if (s->getTarget() == Targeting::OnePlayer)
						{
							std::vector<Unit*> allies = GetAlive(Player);
							int choice1 = SelectTarget(allies);
							if (choice1 == -1)
								continue;
							skillTarget.push_back(allies[choice1]);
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
				attackTargets = GetAlive(Player);
				Unit* target = ChooseEnemyTarget(attackTargets, gen);
				std::cout << target->getName() << "을(를) 향한";
				u->Attack(*target);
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