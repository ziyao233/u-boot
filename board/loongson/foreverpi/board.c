#include <asm/io.h>
#include <linux/bitfield.h>
#include <linux/bitops.h>
#include <linux/io.h>

#define PINCTRL_REGOFF(n)	((n) / 16 * 4)
#define PINCTRL_BITOFF(n)	((n) % 16 * 2)

int board_init(void)
{
	void __iomem *gpiomux = ioremap(0x16000490, 128 / 32 * 4);
	u32 reg;

	/* For GMAC0 */
	for (int i = 28; i <= 39; i++) {
		reg = readl(gpiomux + PINCTRL_REGOFF(i));
		reg &= ~(GENMASK(1, 0) << PINCTRL_BITOFF(i));
		reg |= 0x3 << PINCTRL_BITOFF(i);
		writel(reg, gpiomux + PINCTRL_REGOFF(i));
	}

	return 0;
}
