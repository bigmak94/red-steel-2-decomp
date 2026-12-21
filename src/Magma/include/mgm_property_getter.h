#ifndef MAGMA_PROPERTY_GETTER_H
#define MAGMA_PROPERTY_GETTER_H

// A getter returns its value in the caller's buffer (r3). The host is in r4,
// so CodeWarrior dispatches via __ptmf_scall4. The adjacent setter uses r3
// for the host and calls __ptmf_scall instead.
struct MgmPropertyHost;
struct MgmPropertyValue {
    unsigned long words[3]; // opaque result, following the other 12-byte Magma getters
};

struct MgmPropertyDescriptor {
    unsigned char header[0x0C];
    MgmPropertyValue (MgmPropertyHost::*get)(void*);
};

#endif
