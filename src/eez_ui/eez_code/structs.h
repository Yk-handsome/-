#ifndef EEZ_LVGL_UI_STRUCTS_H
#define EEZ_LVGL_UI_STRUCTS_H

#include "eez-flow.h"

#include <stdint.h>
#include <stdbool.h>

#include "vars.h"

using namespace eez;

enum FlowStructures {
    FLOW_STRUCTURE_COMPARTMENT = 16384
};

enum FlowArrayOfStructures {
    FLOW_ARRAY_OF_STRUCTURE_COMPARTMENT = 81920
};

enum compartmentFlowStructureFields {
    FLOW_STRUCTURE_COMPARTMENT_FIELD_A = 0,
    FLOW_STRUCTURE_COMPARTMENT_FIELD_B = 1,
    FLOW_STRUCTURE_COMPARTMENT_FIELD_C = 2,
    FLOW_STRUCTURE_COMPARTMENT_FIELD_D = 3,
    FLOW_STRUCTURE_COMPARTMENT_NUM_FIELDS
};

struct compartmentValue {
    Value value;
    
    compartmentValue() {
        value = Value::makeArrayRef(FLOW_STRUCTURE_COMPARTMENT_NUM_FIELDS, FLOW_STRUCTURE_COMPARTMENT, 0);
    }
    
    compartmentValue(Value value) : value(value) {}
    
    operator Value() const { return value; }
    
    operator bool() const { return value.isArray(); }
    
    int a() {
        return value.getArray()->values[FLOW_STRUCTURE_COMPARTMENT_FIELD_A].getInt();
    }
    void a(int a) {
        value.getArray()->values[FLOW_STRUCTURE_COMPARTMENT_FIELD_A] = IntegerValue(a);
    }
    
    int b() {
        return value.getArray()->values[FLOW_STRUCTURE_COMPARTMENT_FIELD_B].getInt();
    }
    void b(int b) {
        value.getArray()->values[FLOW_STRUCTURE_COMPARTMENT_FIELD_B] = IntegerValue(b);
    }
    
    int c() {
        return value.getArray()->values[FLOW_STRUCTURE_COMPARTMENT_FIELD_C].getInt();
    }
    void c(int c) {
        value.getArray()->values[FLOW_STRUCTURE_COMPARTMENT_FIELD_C] = IntegerValue(c);
    }
    
    int d() {
        return value.getArray()->values[FLOW_STRUCTURE_COMPARTMENT_FIELD_D].getInt();
    }
    void d(int d) {
        value.getArray()->values[FLOW_STRUCTURE_COMPARTMENT_FIELD_D] = IntegerValue(d);
    }
};

typedef ArrayOf<compartmentValue, FLOW_ARRAY_OF_STRUCTURE_COMPARTMENT> ArrayOfcompartmentValue;

#endif /*EEZ_LVGL_UI_STRUCTS_H*/