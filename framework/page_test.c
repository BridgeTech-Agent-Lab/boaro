/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>

#include "page.h"

enum { B_GLO = 1, B_FX = 2, B_HOME = 3 };

int main(void)
{
    const FmPageDescriptor pages[] = {
        {1u, 1u, B_GLO, B_HOME, FM_PAGE_SHORT, 0u},
        {2u, 2u, B_FX, B_HOME, FM_PAGE_SHORT, 0u},
        {3u, 2u, B_FX, B_HOME, FM_PAGE_SHORT, 0u}
    };
    FmPageController controller;

    fm_page_controller_init(&controller);
    assert(fm_page_controller_select(&controller, pages, 3u, B_FX) == 2u);
    assert(fm_page_controller_page_number(&controller, pages, 3u) == 1u);
    assert(fm_page_controller_page_count(&controller, pages, 3u) == 2u);
    assert(fm_page_controller_select(&controller, pages, 3u, B_FX) == 3u);
    assert(fm_page_controller_page_number(&controller, pages, 3u) == 2u);
    assert(fm_page_controller_select(&controller, pages, 3u, B_FX) == 2u);
    assert(fm_page_controller_select(&controller, pages, 3u, B_GLO) == 1u);
    assert(fm_page_controller_exit_if_pressed(
        &controller, pages, 3u, 1u << B_HOME));
    assert(controller.active_id == FM_PAGE_NONE);
    return 0;
}
