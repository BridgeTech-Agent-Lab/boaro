/* SPDX-License-Identifier: MPL-2.0 */
#ifndef FM1_FRAMEWORK_PAGE_H
#define FM1_FRAMEWORK_PAGE_H

#include <stdint.h>

enum {
    FM_PAGE_NONE = 0u,
    FM_PAGE_MAX = 32u,
    FM_PAGE_SHORT = 1u << 0,
    FM_PAGE_MODAL = 1u << 1
};

typedef struct {
    uint8_t id;
    uint8_t family;
    uint8_t entry_button;
    uint8_t exit_button;
    uint8_t flags;
    uint32_t performance_buttons;
} FmPageDescriptor;

typedef struct {
    uint8_t active_id;
} FmPageRouter;

typedef FmPageRouter FmPageController;

static inline void fm_page_router_init(FmPageRouter *router)
{
    if (router)
        router->active_id = FM_PAGE_NONE;
}

static inline const FmPageDescriptor *fm_page_find(
    const FmPageDescriptor *pages, uint32_t count, uint8_t id)
{
    if (!pages || count > FM_PAGE_MAX)
        return 0;
    for (uint32_t index = 0; index < count; ++index)
        if (pages[index].id == id)
            return &pages[index];
    return 0;
}

static inline uint8_t fm_page_router_select(
    FmPageRouter *router, const FmPageDescriptor *pages, uint32_t count,
    uint8_t button)
{
    const FmPageDescriptor *current;
    uint8_t family = 0u;
    uint32_t first = count;

    if (!router || !pages || count > FM_PAGE_MAX)
        return FM_PAGE_NONE;
    current = fm_page_find(pages, count, router->active_id);
    if (current && (current->flags & FM_PAGE_SHORT) &&
        current->entry_button == button)
        family = current->family;

    for (uint32_t index = 0; index < count; ++index) {
        if (!(pages[index].flags & FM_PAGE_SHORT) ||
            pages[index].entry_button != button)
            continue;
        if (first == count)
            first = index;
        if (family && pages[index].family == family &&
            pages[index].id == router->active_id) {
            for (uint32_t next = index + 1u; next < count; ++next) {
                if ((pages[next].flags & FM_PAGE_SHORT) &&
                    pages[next].family == family) {
                    router->active_id = pages[next].id;
                    return router->active_id;
                }
            }
            break;
        }
    }
    if (first == count)
        return FM_PAGE_NONE;
    router->active_id = pages[first].id;
    return router->active_id;
}

static inline void fm_page_router_exit(FmPageRouter *router)
{
    if (router)
        router->active_id = FM_PAGE_NONE;
}

static inline const FmPageDescriptor *fm_page_router_current(
    const FmPageRouter *router, const FmPageDescriptor *pages, uint32_t count)
{
    return router ? fm_page_find(pages, count, router->active_id) : 0;
}

static inline uint8_t fm_page_router_entry_button(
    const FmPageRouter *router, const FmPageDescriptor *pages, uint32_t count)
{
    const FmPageDescriptor *page = fm_page_router_current(router, pages, count);
    return page ? page->entry_button : 0xFFu;
}

static inline uint32_t fm_page_router_page_number(
    const FmPageRouter *router, const FmPageDescriptor *pages, uint32_t count)
{
    const FmPageDescriptor *page;
    uint32_t number = 0u;

    if (!router || !pages || count > FM_PAGE_MAX)
        return 0u;
    page = fm_page_find(pages, count, router->active_id);
    if (!page || !(page->flags & FM_PAGE_SHORT))
        return 0u;
    for (uint32_t index = 0; index < count; ++index) {
        if (!(pages[index].flags & FM_PAGE_SHORT)
            || pages[index].family != page->family)
            continue;
        ++number;
        if (pages[index].id == page->id)
            return number;
    }
    return 0u;
}

static inline uint32_t fm_page_router_page_count(
    const FmPageRouter *router, const FmPageDescriptor *pages, uint32_t count)
{
    const FmPageDescriptor *page;
    uint32_t total = 0u;

    if (!router || !pages || count > FM_PAGE_MAX)
        return 0u;
    page = fm_page_find(pages, count, router->active_id);
    if (!page || !(page->flags & FM_PAGE_SHORT))
        return 0u;
    for (uint32_t index = 0; index < count; ++index)
        if ((pages[index].flags & FM_PAGE_SHORT)
            && pages[index].family == page->family)
            ++total;
    return total;
}

static inline uint8_t fm_page_router_exit_button(
    const FmPageRouter *router, const FmPageDescriptor *pages, uint32_t count)
{
    const FmPageDescriptor *page = fm_page_router_current(router, pages, count);
    return page ? page->exit_button : 0xFFu;
}

static inline uint32_t fm_page_router_performance_buttons(
    const FmPageRouter *router, const FmPageDescriptor *pages, uint32_t count)
{
    const FmPageDescriptor *page = fm_page_router_current(router, pages, count);
    return page ? page->performance_buttons : 0u;
}

static inline uint8_t fm_page_router_pressed_entry(
    const FmPageDescriptor *pages, uint32_t count, uint32_t pressed)
{
    if (!pages || count > FM_PAGE_MAX)
        return 0xFFu;
    for (uint32_t index = 0; index < count; ++index) {
        const FmPageDescriptor *page = &pages[index];
        if ((page->flags & FM_PAGE_SHORT) && page->entry_button < 32u &&
            (pressed & (1u << page->entry_button)))
            return page->entry_button;
    }
    return 0xFFu;
}

static inline void fm_page_controller_init(FmPageController *controller)
{
    fm_page_router_init(controller);
}

static inline uint8_t fm_page_controller_select(
    FmPageController *controller, const FmPageDescriptor *pages,
    uint32_t count, uint8_t button)
{
    return fm_page_router_select(controller, pages, count, button);
}

static inline void fm_page_controller_exit(FmPageController *controller)
{
    fm_page_router_exit(controller);
}

static inline uint8_t fm_page_controller_entry_button(
    const FmPageController *controller, const FmPageDescriptor *pages,
    uint32_t count)
{
    return fm_page_router_entry_button(controller, pages, count);
}

static inline uint8_t fm_page_controller_exit_button(
    const FmPageController *controller, const FmPageDescriptor *pages,
    uint32_t count)
{
    return fm_page_router_exit_button(controller, pages, count);
}

static inline uint32_t fm_page_controller_page_number(
    const FmPageController *controller, const FmPageDescriptor *pages,
    uint32_t count)
{
    return fm_page_router_page_number(controller, pages, count);
}

static inline uint32_t fm_page_controller_page_count(
    const FmPageController *controller, const FmPageDescriptor *pages,
    uint32_t count)
{
    return fm_page_router_page_count(controller, pages, count);
}

static inline uint32_t fm_page_controller_performance_buttons(
    const FmPageController *controller, const FmPageDescriptor *pages,
    uint32_t count)
{
    return fm_page_router_performance_buttons(controller, pages, count);
}

static inline uint8_t fm_page_controller_pressed_entry(
    const FmPageDescriptor *pages, uint32_t count, uint32_t pressed)
{
    return fm_page_router_pressed_entry(pages, count, pressed);
}

static inline int fm_page_controller_exit_if_pressed(
    FmPageController *controller, const FmPageDescriptor *pages,
    uint32_t count, uint32_t pressed)
{
    uint8_t button = fm_page_controller_exit_button(controller, pages, count);

    if (button >= 32u || !(pressed & (1u << button)))
        return 0;
    fm_page_controller_exit(controller);
    return 1;
}

static inline uint32_t fm_page_controller_led_buttons(
    const FmPageController *controller, const FmPageDescriptor *pages,
    uint32_t count, uint32_t bright_buttons)
{
    uint8_t entry = fm_page_controller_entry_button(controller, pages, count);
    uint8_t exit = fm_page_controller_exit_button(controller, pages, count);

    if (entry < 32u)
        bright_buttons |= 1u << entry;
    if (exit < 32u)
        bright_buttons |= 1u << exit;
    return bright_buttons;
}

#endif
