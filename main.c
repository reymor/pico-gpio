#include <stdio.h>
#include <pico/stdlib.h>
#include <string.h>

#define PICO_CTL_GPIO   21
#define MAX_CMD_LEN     64

void setup_gpio(void);
void process_command(char *cmd);

int main() {
    stdio_init_all();
    setup_gpio();
    char buffer[MAX_CMD_LEN];
    int buf_pos = 0;

    while (true) {
        // Try to read a character with a 0 timeout (non-blocking)
        int c = getchar_timeout_us(0);

        // PICO_ERROR_TIMEOUT means no data is available
        if (c != PICO_ERROR_TIMEOUT) {

            // Check for End Of Line (Enter key)
            if (c == '\n' || c == '\r') {
                if (buf_pos > 0) {
                    buffer[buf_pos] = '\0'; // Null-terminate string
                    process_command(buffer);
                    buf_pos = 0; // Reset buffer
                }
            }
            // Handle Backspace (optional but helpful for humans)
            else if (c == '\b' || c == 0x7F) {
                if (buf_pos > 0) buf_pos--;
            }
            // Normal character
            else {
                if (buf_pos < MAX_CMD_LEN - 1) {
                    buffer[buf_pos++] = (char)c;
                }
            }
        }
    }
}

void sw_set_val(bool value) {
   gpio_put(PICO_DEFAULT_LED_PIN, value);
   gpio_put(PICO_CTL_GPIO, value);
}

void setup_gpio(void) {
    gpio_init(PICO_DEFAULT_LED_PIN);
    gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
    gpio_init(PICO_CTL_GPIO);
    gpio_set_dir(PICO_CTL_GPIO, GPIO_OUT);
    // default to tx (0)
    sw_set_val(false);
}

#define RX_VALUE 1
#define TX_VALUE 0

void process_command(char *cmd) {
    char *token;
    const char delimiter[] = " ";

    // Get the Operation (rx, tx or get)
    // 0 --> tx
    // 1 --> rx
    token = strtok(cmd, delimiter);

    if (token == NULL) return;

    if (strcmp(token, "rx") == 0) {
        sw_set_val(true);
        printf("GPIO set to RX (1)\n");
    } else if (strcmp(token, "tx") == 0) {
        sw_set_val(false);
        printf("GPIO set to TX (0)\n");
    } else if (strcmp(token, "get") == 0) {
        int state = gpio_get(PICO_DEFAULT_LED_PIN);

        if (state == RX_VALUE) {
            printf("STATUS: RX (%d)\n",state) ;
        } else if (state == TX_VALUE) {

            printf("STATUS: TX (%d)\n",state) ;
        }
    } else {
        printf("ERROR: Unknown command\n");
    }
}
