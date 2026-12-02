#include "master/LinkManager.h"

void LinkManager::begin(LinkListener &listener)
{
    for (size_t i = 0; i < MasterConfig::LINK_COUNT; i++)
    {
        links[i] = new SlaveLink(i, MasterConfig::LINKS[i]);
        links[i]->begin(listener);
    }
}

void LinkManager::update(uint32_t now)
{
    for (size_t i = 0; i < MasterConfig::LINK_COUNT; i++)
    {
        if (links[i])
            links[i]->poll(now); 
    }
}
