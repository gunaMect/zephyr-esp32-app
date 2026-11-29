/*
 * Copyright (c) 2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

#define SLEEP_TIME_MS 5000

/* led0 is mapped to the external test LED on GPIO4 by the application overlay. */
#define LED0_NODE DT_ALIAS(led0)

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);

int main(void)
{
	int ret;

	if (!gpio_is_ready_dt(&led)) {
		return 0;
	}

	ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		return 0;
	}

	while (1) {
		ret = gpio_pin_set_dt(&led, 1);
		if (ret < 0) {
			return 0;
		}

		printk("LED state: ON\n");
		k_msleep(SLEEP_TIME_MS);

		ret = gpio_pin_set_dt(&led, 0);
		if (ret < 0) {
			return 0;
		}

		printk("LED state: OFF\n");
		k_msleep(SLEEP_TIME_MS);
	}

	return 0;
}
