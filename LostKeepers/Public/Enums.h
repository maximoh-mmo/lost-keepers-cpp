#pragma once

template<typename T>
static FString EnumToString(const T Value)
{
	if (UEnum* Enum = StaticEnum<T>())
	{
		return Enum->GetNameStringByValue(static_cast<int64>(Value));
	}
	return TEXT("null");
}

UENUM()
enum EEquippedCharacter
{
	Anya,
	Kaelan,
	Lyra
};