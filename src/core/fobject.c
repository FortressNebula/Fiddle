#include "fobject.h"
#include <stddef.h>
#include <stdlib.h>

void update_nothing(void *state, FRenderer *renderer, FObject *chain_head) {}
void draw_nothing(void *state, FGraphicsContext *ctx, void *special_ctx) {}
void destroy_nothing(void *state) {}
void free_state(void *state) {free(state);}

void make_static(FObject *updater)
{
    updater->state = NULL;
    updater->laziness = 0;
    updater->bitmask = 0;
    updater->next = NULL;
    updater->update = update_nothing;
    updater->destroy = destroy_nothing;
}

void make_renderless(FObject *updater)
{
    FRenderer renderer;
    renderer.z = 0;
    renderer.state = NULL;
    renderer.next = NULL;
    renderer.render = draw_nothing;
    renderer.destroy = destroy_nothing;
    updater->renderer = renderer;
}

void attach_fobject(FObject *chain_head, FObject *updater)
{
    while (chain_head->next != NULL)
        chain_head = chain_head->next;
    
    chain_head->next = updater;
}

void attach_renderer(FRenderer *chain_head, FRenderer *renderer)
{
    if (renderer->render == draw_nothing && renderer->destroy == destroy_nothing)
        return;
    
    while (chain_head->next != NULL)
        chain_head = chain_head->next;
    
    chain_head->next = renderer;
}


void destroy_fobjects(FObject *chain_head)
{
    if (chain_head->next != NULL)
    {
        destroy_fobjects(chain_head->next);
    }
    
    chain_head->renderer.destroy(chain_head->renderer.state);
    chain_head->destroy(chain_head->state);
}

FObject* safe_traverse_fobjects(FObject *current, int laziness)
{
    if (current->laziness >= laziness) return NULL;
    return current->next;
}