#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

#define CHUNK 4096

// the map
typedef struct s_map
{
    char *data;
    size_t rows;
    size_t width;
}   t_map;

// saqare
typedef struct s_square
{
    size_t size;
    size_t x;
    size_t y;
}   t_square;

static void copy_bytes(char *dst, const char *src, size_t n)
{
    size_t i;

    for (i = 0; i < n; i++)
        dst[i] = src[i];
}

// Read exactly n bytes
static size_t read_full(int fd, char *buf, size_t n)
{
    size_t  done;
    ssize_t ret;

    done = 0;
    while (done < n)
    {
        ret = read(fd, buf + done, n - done);
        if (ret <= 0)
            break ;
        done += (size_t)ret;
    }
    return (done);
}


static int read_rows(int fd, size_t *rows)
{
    char    c;
    size_t  value;
    int     digits;

    value = 0;
    digits = 0;
    while (read(fd, &c, 1) == 1)
    {
        if (c == '\n')
        {
            *rows = value;
            return (digits > 0 && value > 0);
        }
        if (c < '0' || c > '9' || value > 100000000)
            return (0);
        value = value * 10 + (size_t)(c - '0');
        digits++;
    }
    return (0);
}

static char *read_first_row(int fd, size_t *len, size_t *width)
{
    char *buf;
    char *bigger;
    size_t cap;
    size_t i;
    ssize_t ret;

    cap = CHUNK;
    *len = 0;
    i = 0;
    buf = malloc(cap);
    while (buf)
    {
        ret = read(fd, buf + *len, cap - *len);
        if (ret <= 0)
            break ;
        *len += (size_t)ret;
        while (i < *len && buf[i] != '\n')
            i++;
        if (i < *len)
        {
            *width = i;
            return (buf);
        }
        if (*len == cap)
        {
            cap *= 2;
            bigger = malloc(cap);
            if (bigger)
                copy_bytes(bigger, buf, *len);
            free(buf);
            buf = bigger;
        }
    }
    free(buf);
    return (NULL);
}

static int check_map(const t_map *map)
{
    const char *row;
    size_t x;
    size_t y;

    for (y = 0; y < map->rows; y++)
    {
        row = map->data + y * (map->width + 1);
        for (x = 0; x < map->width; x++)
            if (row[x] != '.' && row[x] != 'o')
                return (0);
        if (row[map->width] != '\n')
            return (0);
    }
    return (1);
}

static int load_board(int fd, t_map *map)
{
    char *head;
    char extra;
    size_t len;
    size_t total;

    head = read_first_row(fd, &len, &map->width);
    if (!head)
        return (0);
    total = 0;
    if (map->width > 0 && map->rows <= (size_t)-1 / (map->width + 1))
        total = map->rows * (map->width + 1);
    if (total >= len)
        map->data = malloc(total);
    if (map->data)
        copy_bytes(map->data, head, len);
    free(head);
    if (!map->data)
        return (0);
    if (read_full(fd, map->data + len, total - len) != total - len)
        return (0);
    if (read(fd, &extra, 1) != 0)
        return (0);
    return (check_map(map));
}

static int load_map(const char *path, t_map *map)
{
    int fd;
    int ok;

    fd = open(path, O_RDONLY);
    if (fd < 0)
        return (0);
    ok = read_rows(fd, &map->rows) && load_board(fd, map);
    close(fd);
    return (ok);
}

static size_t min3(size_t a, size_t b, size_t c)
{
    if (b < a)
        a = b;
    if (c < a)
        a = c;
    return (a);
}

static int solve(const t_map *map, t_square *best)
{
    size_t *dp;
    size_t x;
    size_t y;
    size_t up;
    size_t diag;

    dp = malloc(map->width * sizeof(*dp));
    if (!dp)
        return (0);
    for (x = 0; x < map->width; x++)
        dp[x] = 0;
    for (y = 0; y < map->rows; y++)
    {
        diag = 0;
        for (x = 0; x < map->width; x++)
        {
            up = dp[x];
            if (map->data[y * (map->width + 1) + x] == 'o')
                dp[x] = 0;
            else
                dp[x] = 1 + min3(up, x ? dp[x - 1] : 0, diag);
            diag = up;
            if (dp[x] > best->size)
            {
                best->size = dp[x];
                best->x = x;
                best->y = y;
            }
        }
    }
    free(dp);
    return (1);
}

static void draw_square(t_map *map, const t_square *sq)
{
    size_t x;
    size_t y;
    for (y = 0; y < sq->size; y++)
        for (x = 0; x < sq->size; x++)
            map->data[(sq->y - y) * (map->width + 1) + sq->x - x] = 'x';
}

static int write_all(int fd, const char *buf, size_t n)
{
    size_t done;
    ssize_tret;

    done = 0;
    while (done < n)
    {
        ret = write(fd, buf + done, n - done);
        if (ret <= 0)
            return (0);
        done += (size_t)ret;
    }
    return (1);
}

int main(int argc, char **argv)
{
    t_map       map = {NULL, 0, 0};
    t_square    best = {0, 0, 0};
    int         ok;

    if (argc != 2)
    {
        write_all(STDERR_FILENO, "usage: my_bsq file\n", 19);
        return (1);
    }
    ok = load_map(argv[1], &map) && solve(&map, &best);
    if (ok)
    {
        draw_square(&map, &best);
        ok = write_all(STDOUT_FILENO, map.data,
                map.rows * (map.width + 1));
    }
    else
        write_all(STDERR_FILENO, "map error\n", 10);
    free(map.data);
    return (ok ? 0 : 1);
}
