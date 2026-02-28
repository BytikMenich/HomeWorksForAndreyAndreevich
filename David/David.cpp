#include <iostream>
#include "character.h"
#include <cmath>

// -------- Characteristics

/// <summary>
/// Конструктор по умолчанию. Инициализирует базовые характеристики.
/// </summary>
Characteristics::Characteristics() : strength(15), dexterity(14), constitution(13), wisdom(12), intelligence(10), charisma(8), armorClass(12) {}

/// <summary>
/// Конструктор с параметрами.
/// </summary>
/// <param name="_strength">Сила.</param>
/// <param name="_dexterity">Ловкость.</param>
/// <param name="_constitution">Телосложение.</param>
/// <param name="_wisdom">Мудрость.</param>
/// <param name="_intelligence">Интеллект.</param>
/// <param name="_charisma">Харизма.</param>
/// <param name="_armorClass">Класс брони.</param>
Characteristics::Characteristics(int _strength, int _dexterity, int _constitution, int _wisdom, int _intelligence, int _charisma, int _armorClass)
{
	strength = _strength;
	dexterity = _dexterity;
	constitution = _constitution;
	intelligence = _intelligence;
	wisdom = _wisdom;
	charisma = _charisma;
	armorClass = _armorClass;
}

/// <summary>
/// Вычисляет модификатор характеристики.
/// </summary>
/// <param name="characteristic">Значение характеристики.</param>
/// <returns>Модификатор характеристики.</returns>
int Characteristics::CountModificator(int characteristic)
{
	return floor((characteristic - 10) / 2);
}

/// <summary>
/// Выводит характеристики персонажа в консоль.
/// </summary>
void Characteristics::PrintCharacteristics()
{
	cout << TOP_BORDER << endl;
	cout << "\t----Ваши текущие характеристики----" << endl;
	cout << "Сила: " << strength << endl;
	cout << "Ловкость: " << dexterity << endl;
	cout << "Телосложение: " << constitution << endl;
	cout << "Интеллект: " << intelligence << endl;
	cout << "Мудрость: " << wisdom << endl;
	cout << "Харизма: " << charisma << endl;
	cout << "Класс доспехов: " << armorClass << endl;
	cout << TOP_BORDER << endl;
}

// --------- Character

/// <summary>
/// Конструктор персонажа по умолчанию.
/// </summary>
Character::Character()
{
	name = "Безымянный";
	health = 10;
	maxHealth = health;
	healthFlasks = 3;
	damageFace = 4;
	specialCooldown = 0;
	gold = 10;
	uniqueAbilityDifficulty = 10;
	minion = nullptr;
	minionSpawned = false;
	appearance.skinColor = "Не выбран";
	appearance.hairColor = "Не выбран";
}

/// <summary>
/// Конструктор персонажа с миньоном.
/// </summary>
/// <param name="_name">Имя.</param>
/// <param name="_health">Здоровье.</param>
/// <param name="_damageFace">Грани кубика урона.</param>
/// <param name="_specialCooldown">Перезарядка способности.</param>
/// <param name="_startGold">Начальное золото.</param>
/// <param name="_minion">Миньон персонажа.</param>
/// <param name="_uniqueAbilityDifficulty">Сложность уникальной способности.</param>
Character::Character(string _name, int _health, int _damageFace, int _specialCooldown, int _startGold, Character& _minion, int _uniqueAbilityDifficulty)
{
	name = _name;
	health = _health;
	damageFace = _damageFace;
	maxHealth = health;
	healthFlasks = 3;
	specialCooldown = _specialCooldown;
	minion = &_minion;
	uniqueAbilityDifficulty = _uniqueAbilityDifficulty;
	gold = _startGold;
}

/// <summary>
/// Конструктор персонажа без миньона.
/// </summary>
/// <param name="_name">Имя.</param>
/// <param name="_health">Здоровье.</param>
/// <param name="_damageFace">Грани кубика урона.</param>
/// <param name="_specialCooldown">Перезарядка способности.</param>
/// <param name="_startGold">Начальное золото.</param>
Character::Character(string _name, int _health, int _damageFace, int _specialCooldown, int _startGold)
{
	name = _name;
	health = _health;
	damageFace = _damageFace;
	maxHealth = health;
	healthFlasks = 3;
	specialCooldown = _specialCooldown;
	gold = _startGold;
}

/// <summary>
/// Выводит текущий статус персонажа.
/// </summary>
void Character::PrintStatus()
{
	cout << endl << name << " –— HP: " << health << "/" << maxHealth;
	cout << " | Золото: " << gold;

	if (specialCooldown > 0) cout << " | Особая атака недоступна (" << specialCooldown << ")" << endl;
	else cout << endl;
	cout << "На данный момент у " << name << " " << healthFlasks << " зелий лечения" << endl;
}

/// <summary>
/// Добавляет золото персонажу.
/// </summary>
/// <param name="amount">Количество золота.</param>
void Character::AddGold(int amount)
{
	gold += amount;
	cout << name << " получает " << amount << " золота!" << endl;
}

/// <summary>
/// Уменьшает золото персонажа.
/// </summary>
/// <param name="amount">Количество золота.</param>
void Character::RemoveGold(int amount)
{
	gold -= amount;
}

/// <summary>
/// Покупка предмета.
/// </summary>
/// <param name="cost">Стоимость предмета.</param>
/// <returns>True если покупка успешна.</returns>
bool Character::BuyItem(int cost)
{
	if (gold >= cost)
	{
		gold -= cost;
		cout << name << " покупает предмет за " << cost << " золота!" << endl;
		return true;
	}
	else
	{
		cout << "Недостаточно золота! Нужно: " << cost << ", есть: " << gold << endl;
		return false;
	}
}

/// <summary>
/// Базовая атака по другому персонажу.
/// </summary>
/// <param name="other">Цель атаки.</param>
void Character::BasicAttack(Character& other)
{
	cout << endl << name << " пытается атаковать " << other.name << "..." << endl;
	Results result = CheckSuccess(this, characteristics.strength, other.characteristics.armorClass);
	// остальной код без изменений
}

/// <summary>
/// Особая атака персонажа.
/// </summary>
void Character::SpecialAttack()
{
}

/// <summary>
/// Отображает инвентарь персонажа.
/// </summary>
void Character::ShowInventory()
{
	// код без изменений
}

/// <summary>
/// Увеличивает здоровье.
/// </summary>
/// <param name="amount">Количество HP.</param>
void Character::IncreaseHealth(int amount)
{
	health += amount;
	if (health > maxHealth) health = maxHealth;
}

/// <summary>
/// Уменьшает здоровье.
/// </summary>
/// <param name="amount">Количество урона.</param>
void Character::DecreaseHealth(int amount)
{
	health -= amount;
	if (health < 0) health = 0;
}

/// <summary>
/// Использование зелья лечения.
/// </summary>
/// <param name="difficulty">Сложность проверки.</param>
void Character::Heal(int difficulty)
{
	// код без изменений
}

/// <summary>
/// Попытка сбежать от противника.
/// </summary>
/// <param name="other">Противник.</param>
/// <returns>True если побег успешен.</returns>
bool Character::Flee(Character& other)
{
	// код без изменений
}

/// <summary>
/// Проверка успешности побега.
/// </summary>
/// <param name="difficulty">Сложность проверки.</param>
/// <returns>True если проверка успешна.</returns>
bool Character::CheckFleeSuccess(int difficulty)
{
	// код без изменений
}