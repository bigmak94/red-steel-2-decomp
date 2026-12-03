#include "ai2cpp/interfaces.h"

struct S_PawnComponent {
    long f00; long f04; long f08; long f0C; long f10; long f14;
    long f18; long f1C; long f20; long f24; long f28;
    S_PawnComponent();
    S_PawnComponent(const S_PawnComponent& o);
};

S_PawnComponent::S_PawnComponent() {
    f00 = 0;
    f04 = 0;
}

S_PawnComponent::S_PawnComponent(const S_PawnComponent& o) {
    f00 = o.f00; f04 = o.f04; f08 = o.f08; f0C = o.f0C;
    f10 = o.f10; f14 = o.f14; f18 = o.f18; f1C = o.f1C;
    f20 = o.f20; f24 = o.f24; f28 = o.f28;
}
