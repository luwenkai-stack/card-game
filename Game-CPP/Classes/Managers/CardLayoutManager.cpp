#include "CardLayoutManager.h"

void CardLayoutManager::updateCardPosition(const CardModel& cardModel, Node* node)
{
	if(node)
		node->setPosition(cardModel.position);
}

void CardLayoutManager::layoutCards(const std::vector<CardModel>& cardModels, const std::vector<Node*>& nodes)
{
	int count = std::min(cardModels.size(), nodes.size());
    	for (int i = 0; i < count; i++)
    	{
        	updateCardPosition(cardModels[i], nodes[i]);
    	}
}
