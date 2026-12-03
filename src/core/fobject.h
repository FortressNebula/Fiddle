#pragma once
#include "graphics/rendering.h"

// Fiddle object
typedef struct FObject FObject;
// FObject renderer component
typedef struct FRenderer FRenderer;

struct FRenderer {
    // How late the renderer renders
    // Higher z values render later and above other components,
    // with negative values rendering before the engine itself
    int z;
    // User-defined state for the renderer
    // Should be freed in the destroy method
    void *state;

    // Render the FObject, ran after updating
    // @param state the state of the renderer as defined by the user
    void (*render)(void *state, FGraphicsContext *ctx, void *special_ctx);
    // Destroy the FObject, ran just before object destruction
    // Destroyed in the order specified by the FObject's laziness, not z-index
    // @param state the state of the renderer as defined by the user
    void (*destroy)(void *state);

    // Do not touch! Pointer to the next renderer in the linked list
    FRenderer *next;
};

struct FObject {
    // How late the FObject updates
    // Lower laziness causes the update and destroy methods to be ran sooner,
    // with negative values happening before the engine itself
    int laziness;
    // Everything the FObject needs to know about itself
    // Should be freed in the destroy method
    void *state;
    // Unsigned integer that can be used as a bitmask
    // Not passed to update method, but guaranteed to exist in
    // every FObject component. Useful to check against others
    unsigned int bitmask;
    // The renderer component of the FObject
    FRenderer renderer;

    // Update the FObject, ran before rendering
    // @param state the state as defined by the user
    // @param renderer a pointer to the FObject's renderer component
    // @param chain_head a pointer to traverse the global FObject linked list. Only use safe traversal!
    void (*update)(void *state, FRenderer *renderer, FObject *chain_head);
    // Destroy the FObject, ran after the renderer component has been destroyed
    // Destroyed in reverse laziness order, so laziest objects are destroyed first
    // @param state the state as defined by the user
    void (*destroy)(void *state);

    // Do not touch! Pointer to the next FObject in the linked list
    FObject *next;
};

// Dummy update method
// Assign to an update method if object is static
void update_nothing(void *state, FRenderer *renderer, FObject *chain_head);
// Dummy draw method
// Assign to a render method if object is invisible
void draw_nothing(void *state, FGraphicsContext *ctx, void *special_ctx);
// Dummy destruction method
// Assign if object has no state to destroy
void destroy_nothing(void *state);
// Generic destructor, frees the state
void free_state(void *state);

// Updaterless FObject creator
// Doesn't define renderer!
void make_static(FObject *object);
// Renderless FObject creator
// Doesn't define update behaviour!
void make_renderless(FObject *object);

// Attach a FObject to a linked list chain
void attach_fobject(FObject *chain_head, FObject *updater);
// Attach a renderer to a linked list chain
void attach_renderer(FRenderer *chain_head, FRenderer *renderer);

// Destroy an FObject linked list chain
void destroy_fobjects(FObject *chain_head);

// Safely get the next FObject in a linked list chain, returning NULL when an object with the same laziness is met
// Ensures only stable memory is exposed
FObject* safe_traverse_fobjects(FObject *current, int laziness);