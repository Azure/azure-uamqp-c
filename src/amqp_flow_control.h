// Copyright (c) Microsoft. All rights reserved.
// Licensed under the MIT license. See LICENSE file in the project root for full license information.

#ifndef AMQP_FLOW_CONTROL_H
#define AMQP_FLOW_CONTROL_H

#include <stdint.h>

static inline uint32_t amqp_flow_remaining_credit(uint32_t next_sent, uint32_t next_received, uint32_t credit)
{
    /* Forward distance in the wrapping serial space. Distances of half the
       space or more do not identify an unambiguous outstanding count. */
    uint32_t outstanding = next_sent - next_received;
    return (outstanding <= INT32_MAX && outstanding < credit) ? credit - outstanding : 0;
}

#endif /* AMQP_FLOW_CONTROL_H */
