#include "dsl.h"

// Every DSL tag is given the class "dsl-<tag name>".
const char *const default_stylesheet = R"css(.dsl-m0 { margin-left: 0; }
.dsl-m1 { margin-left: 9px; }
.dsl-m2 { margin-left: 18px; }
.dsl-m3 { margin-left: 27px; }
.dsl-m4 { margin-left: 36px; }
.dsl-m5 { margin-left: 45px; }
.dsl-m6 { margin-left: 54px; }
.dsl-m7 { margin-left: 63px; }
.dsl-m8 { margin-left: 72px; }
.dsl-m9 { margin-left: 81px; }
.dsl-p { color: green; font-style: italic; }
.dsl-ex { color: grey; }
/* [c some_colour] overrides --dsl-color in its style attribute */
.dsl-c { --dsl-color: darkgreen; color: var(--dsl-color); }
)css";
