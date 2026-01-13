#include "nrf_delay.h"
#include "dli_relay.h"
#include <stdlib.h>

static void dli_relay_outlet_enable(uint32_t idx)
{
    nrf_gpio_pin_write(idx, 1);
}

static void dli_relay_outlet_disable(uint32_t idx)
{
    nrf_gpio_pin_write(idx, 0);
}

static void dli_relay_outlet_invert(uint32_t idx)
{
    nrf_gpio_pin_toggle(idx);
}

static int dli_relay_state_get(uint32_t idx)
{
    return (int)nrf_gpio_pin_read(idx);
}

void dli_relay_init(void)
{
    // Configure the pins as outputs
    nrf_gpio_cfg_output(KEYESTUDIO_RELAY_1);
    nrf_gpio_cfg_output(KEYESTUDIO_RELAY_2);
    nrf_gpio_cfg_output(KEYESTUDIO_RELAY_3);
    nrf_gpio_cfg_output(KEYESTUDIO_RELAY_4);

    // Disable the outputs
    dli_relay_outlet_disable(KEYESTUDIO_RELAY_1);
    dli_relay_outlet_disable(KEYESTUDIO_RELAY_2);
    dli_relay_outlet_disable(KEYESTUDIO_RELAY_3);
    dli_relay_outlet_disable(KEYESTUDIO_RELAY_4);
}

void dli_relay_button_check(void)
{
    bool button_pressed = false;

    for (uint32_t i = 0; i < BUTTONS_NUMBER; i++)
    {
        button_pressed |= bsp_board_button_state_get(i);
    }

    if (button_pressed)
    {
        dli_relay_outlets_switch(NULL, 0, NULL);

        // Delay for half a second for debounce purposes
        nrf_delay_ms(500);
    }
}

static int dli_relay_get(nrf_cli_t const * p_cli, size_t argc, char **argv)
{
    if (argc < 2)
    {
        if (p_cli != NULL)
        {
            nrf_cli_error(p_cli, "Please indicate which relay - 1, 2, 3, or 4");
            return -1;
        }
    }

    int relay = 0;
    switch (argv[1][0])
    {
        case '1':
            relay = KEYESTUDIO_RELAY_1;
            break;

        case '2':
            relay = KEYESTUDIO_RELAY_2;
            break;

        case '3':
            relay = KEYESTUDIO_RELAY_3;
            break;

        case '4':
            relay = KEYESTUDIO_RELAY_4;
            break;

        default:
            if (p_cli != NULL)
            {
                nrf_cli_error(p_cli, "Please indicate which relay - 1, 2, 3, or 4");
                return -1;
            }
    }

    return relay;
}

void dli_relay_enable(nrf_cli_t const * p_cli, size_t argc, char **argv)
{
    int relay = dli_relay_get(p_cli, argc, argv);
    if (relay >= 0)
    {
        dli_relay_outlet_enable(relay);
        nrf_cli_error(p_cli, "Relay %c enabled", argv[1][0]);
    }
}

void dli_relay_disable(nrf_cli_t const * p_cli, size_t argc, char **argv)
{
    int relay = dli_relay_get(p_cli, argc, argv);
    if (relay >= 0)
    {
        dli_relay_outlet_disable(relay);
        nrf_cli_error(p_cli, "Relay %c disabled", argv[1][0]);
    }
}

void dli_relay_outlets_switch(nrf_cli_t const * p_cli, size_t argc, char **argv)
{
    dli_relay_outlet_invert(DLI_RELAY_OUTLET_NORMALLY_OFF_T);
    dli_relay_outlet_invert(DLI_RELAY_OUTLET_NORMALLY_ON);
    dli_relay_outlet_invert(DLI_RELAY_OUTLET_NORMALLY_OFF_B);

    dli_relay_outlets_status(p_cli, argc, argv);
}

void dli_relay_outlets_status(nrf_cli_t const * p_cli, size_t argc, char **argv)
{
    if (p_cli != NULL)
    {
        nrf_cli_error(p_cli, "%u %u", dli_relay_state_get(DLI_RELAY_OUTLET_NORMALLY_OFF_T), dli_relay_state_get(DLI_RELAY_OUTLET_NORMALLY_ON));
        nrf_cli_error(p_cli, "%u %u", dli_relay_state_get(DLI_RELAY_OUTLET_NORMALLY_OFF_B), dli_relay_state_get(DLI_RELAY_OUTLET_ALWAYS_ON));
    }
}
