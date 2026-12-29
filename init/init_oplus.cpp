/*
 * Copyright (C) 2022-2023 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include <cstdlib>
#include <cstring>
#include <string>

#include <android-base/logging.h>
#include <android-base/properties.h>

#define _REALLY_INCLUDE_SYS__SYSTEM_PROPERTIES_H_
#include <sys/_system_properties.h>

using android::base::GetProperty;
#include "init_oplus.h"

/*
 * SetProperty does not allow updating read only properties and as a result
 * does not work for our use case. Write "OverrideProperty" to do practically
 * the same thing as "SetProperty" without this restriction.
 */
void OverrideProperty(char const prop[], char const value[]) {
    prop_info* pi = (prop_info*)__system_property_find(prop);
    if (pi != nullptr)
        __system_property_update(pi, value, strlen(value));
    else
        __system_property_add(prop, strlen(prop), value, strlen(value));
}

void load_props(const OplusVariant& v) {
    const auto OverrideRoProperty = [](const char* source, const char* prop, const char* value,
                                       bool product) {
        std::string PropertyName = "ro.";

        if (product) PropertyName += "product.";
        if (source != nullptr) PropertyName += source;
        if (!product) PropertyName += "build.";
        PropertyName += prop;

        OverrideProperty(PropertyName.c_str(), value);
    };

    for (const auto& source : RO_PROP_SOURCES) {
        OverrideRoProperty(source, "model", v.model, true);
        OverrideRoProperty(source, "name", v.model, true);
        OverrideRoProperty(source, "device", v.device, true);
        OverrideRoProperty(source, "marketname", v.marketname, true);
        OverrideRoProperty(source, "fingerprint", v.fingerprint, false);
    }
    OverrideRoProperty(nullptr, "product", v.model, false);
    OverrideProperty("ro.vendor.oplus.market.name", v.marketname);
    OverrideProperty("ro.vendor.oplus.market.enname", v.marketname);
    OverrideProperty("bluetooth.device.default_name", v.marketname);
    OverrideProperty("vendor.usb.product_string", v.marketname);
}

static long parse_boot_int(const char* prop) {
    std::string val = GetProperty(prop, "0");
    if (val.empty()) return 0;
    char* end = nullptr;
    long parsed = std::strtol(val.c_str(), &end, 10);
    return (end != val.c_str() && *end == '\0') ? parsed : 0;
}

/*
 * Only for read-only properties. Properties that can be wrote to more
 * than once should be set in a typical init script (e.g. init.oplus.hw.rc)
 * after the original property has been set.
 */
void vendor_load_properties() {
    auto prjname = parse_boot_int("ro.boot.prjname");
    auto region = parse_boot_int("ro.boot.hw_region_id");

    switch (prjname) {
        // udon
        case 22881:  // IN
            OverrideProperty("ro.product.product.model", "CPH2487");
            break;
        // ovaltine
        case 21841:  // CN - Ace Pro
            load_props(OVALTINE_VARIANTS[4]);
            break;
        case 21842: {  // IN / EU / NA / TMO - 10T
            size_t idx = (region >= 1 && region <= 4) ? static_cast<size_t>(region - 1) : 1;
            load_props(OVALTINE_VARIANTS[idx]);
            break;
        }
        default:
            LOG(ERROR) << "Unexpected project name: " << prjname;
    }
}
