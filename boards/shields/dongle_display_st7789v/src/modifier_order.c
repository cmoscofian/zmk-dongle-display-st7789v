#include <modifier_order.h>
#include <symbols.h>
#include <string.h>
#include <ctype.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(modifier_order, CONFIG_ZMK_LOG_LEVEL);

#define MODIFIER_ORDER_DEFAULT "CASM"

static enum modifier_type order[MOD_TYPE_COUNT] =
{
	MOD_TYPE_CTRL,
	MOD_TYPE_ALT,
	MOD_TYPE_SHIFT,
	MOD_TYPE_META,
};

static const char *texts[MOD_TYPE_COUNT] =
{
	"CTRL",
	"ALT",
	"SHFT",
	"META",
};

static enum modifier_type
char_to_modifier(char ch)
{
	switch (toupper((unsigned char)ch))
	{
		case 'C': return MOD_TYPE_CTRL;
		case 'A': return MOD_TYPE_ALT;
		case 'S': return MOD_TYPE_SHIFT;
		case 'M': return MOD_TYPE_META;
		default:  return MOD_TYPE_COUNT;
	}
}

static bool
parse_modifier_order(const char *order_str)
{
	if (!order_str || strlen(order_str) != MOD_TYPE_COUNT)
	{
		return 0;
	}

	bool seen[MOD_TYPE_COUNT] =
	{
		false,
		false,
		false,
		false,
	};
	enum modifier_type temp[MOD_TYPE_COUNT];

	for (int i = 0; i < MOD_TYPE_COUNT; i++)
	{
		enum modifier_type type = char_to_modifier(order_str[i]);
		if (type >= MOD_TYPE_COUNT || seen[type])
		{
			return false;
		}
		seen[type] = true;
		temp[i] = type;
	}

	memcpy(order, temp, sizeof(order));
	return true;
}

static int
modifier_order_init(void)
{
	if (!parse_modifier_order("CASM"))
	{
		LOG_WRN("Invalid modifier order '%s', using default '%s'", "CASM", MODIFIER_ORDER_DEFAULT);
	}
	return 0;
}

SYS_INIT(modifier_order_init, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);

enum modifier_type
modifier_order_get(int position)
{
	if (position < 0 || position >= MOD_TYPE_COUNT)
	{
		LOG_WRN("Invalid modifier position %d", position);
		return MOD_TYPE_META;
	}
	return order[position];
}

bool
modifier_order_uses_symbols(void)
{
	return IS_ENABLED(CONFIG_PROSPECTOR_MODIFIER_OS_MAC);
}

bool
modifier_order_is_windows(void)
{
	return IS_ENABLED(CONFIG_PROSPECTOR_MODIFIER_OS_WINDOWS);
}

const char *
modifier_order_get_symbol(int position)
{
	return texts[modifier_order_get(position)];
}

const char *
modifier_order_get_text(int position)
{
	return texts[modifier_order_get(position)];
}
