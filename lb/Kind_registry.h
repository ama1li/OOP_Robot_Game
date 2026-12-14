#ifndef KIND_REGISTRY_H_
#define KIND_REGISTRY_H_

#include <functional>
#include <map>
#include <memory>
#include <utility>
#include <vector>

template <typename Kind, typename Product> // шаблонный класс, можно использовать оин и тот же класс для разных типов данных
class KindRegistry {
public:
	using Creator = std::function<std::unique_ptr<Product>()>; //создает объект и возвращает указатель на него
	bool Register(Kind kind, Creator creator) {
		if (!creator) {
			return false;
		}
		return creators_.emplace(kind, std::move(creator)).second; //добавляет новую пару в map, без возможности дублирования
	}

	std::unique_ptr<Product> Create(Kind kind) const {
		const auto creatorIterator = creators_.find(kind); //Ищем в map запись с нужным ключом.
		if (creatorIterator == creators_.end()) {
			return nullptr;
		}
		return creatorIterator->second(); //ссоздаёт объект по его идентификатору
	}

	std::vector<Kind> GetAllKinds() const { //возвращаем список всех зарегистр типов 
		std::vector<Kind> kinds;
		kinds.reserve(creators_.size()); 
		for (const auto& kindAndCreator : creators_) { //проходимся по всем элементам map
			kinds.push_back(kindAndCreator.first); 
		}
		return kinds;
	}

private:
	std::map<Kind, Creator> creators_; //словарь, который хранит пары 
};

#endif
