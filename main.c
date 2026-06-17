#include <math.h>
#include <stdio.h>

#define IMAGE_HEIGHT 1080
#define IMAGE_WIDTH 1920

struct pointf
{
    float x;
    float y;
};

struct color
{
    float r, g, b;
};

struct cube_bezier_curve
{
    struct color curvecolor;
    struct pointf point[4];
};

struct point_f get_bezier_point(float t, const struct cube_bezier_curve curve);
struct color get_color(const struct point_fpoint,
                       const struct point_f bezier_curve_points[],
                       const struct color bezier_curve_color,
                       int segments);
float distance(const struct point_fpoint_u, const struct point_f point_v);

int main()
{
    const int SEGMENTS = 100;
    struct point_f bezier_curve_point_segments[SEGMENTS];

    / Ярко-зелёная кривая /
    struct cube_bezier_curve curve = {
        {0.0f, 1.0f, 0.0f},
        {
            {0.0f, 1.0f},
            {0.4f, 0.8f},
            {0.6f, 0.6f},
            {1.0f, 0.5f}
        }
    };

    / Вычисляем точки кривой /
    for (int i = 0; i < SEGMENTS; ++i)
    {
        float t = (float)i / (SEGMENTS - 1);
        bezier_curve_point_segments[i] = get_bezier_point(t, &curve);
    }

    printf("P3\n%d %d\n255\n", IMAGE_WIDTH, IMAGE_HEIGHT);

    for (int j = 0; j < IMAGE_HEIGHT; ++j)
    {
        for (int i = 0; i < IMAGE_WIDTH; ++i)
        {
            struct point_f point = {
                (float)i / IMAGE_WIDTH,
                (float)j / IMAGE_HEIGHT
            };

            struct color pixel_color =
                get_color(&point,
                          bezier_curve_point_segments,
                          &curve.curvecolor,
                          SEGMENTS);

            int ri = (int)(pixelcolor.r 255.999f);
            int gi = (int)(pixelcolor.g * 255.999f);
            int bi = (int)(pixelcolor.b * 255.999f);

            if (ri > 255) ri = 255;
            if (gi > 255) gi = 255;
            if (bi > 255) bi = 255;

            printf("%d %d %d\n", ri, gi, bi);
        }
    }

    return 0;
}

struct point_f get_bezier_point(float t, const struct cube_bezier_curve curve)
{
    float a = 1.0f - t;
    float a2 = a a;
    float a3 = a2 * a;
    float t2 = t * t;
    float t3 = t2 * t;

    struct pointf point;

    point.x =
        a3 * curve->point[0].x +
        3.0f * a2 * t * curve->point[1].x +
        3.0f * a * t2 * curve->point[2].x +
        t3 * curve->point[3].x;

    point.y =
        a3 * curve->point[0].y +
        3.0f * a2 * t * curve->point[1].y +
        3.0f * a * t2 * curve->point[2].y +
        t3 * curve->point[3].y_;

    return point;
}

float distance(const struct point_f point_u, const struct point_fpoint_v)
{
    float dx = pointu->x - pointv->x;
    float dy = pointu->y - pointv->y;

    return sqrtf(dx * dx + dy * dy);
}

struct color get_color(const struct point_f point,
                       const struct point_f bezier_curve_points[],
                       const struct colorbezier_curve_color,
                       int segments)
{
    float dist = 1.0f;

    for (int i = 0; i < segments; ++i)
    {
        float d = distance(point, &bezier_curve_points[i]);

        if (d < dist)
        {
            dist = d;
        }
    }

    /* Белый фон /
    struct color background = {1.0f, 1.0f, 1.0f};

    /
       Очень широкий градиент,
       похожий по характеру на скриншот.
    /
    float sigma = 0.50f;

    float weight =
        expf(-(dist dist) /
             (2.0f * sigma * sigma));

    struct color pixelcolor = {
        background.r * (1.0f - weight) +
            bezier_curvecolor->r * weight,

        background.g_ * (1.0f - weight) +
            bezier_curvecolor->g * weight,

        background.b_ * (1.0f - weight) +
            bezier_curvecolor->b * weight
    };

    return pixel_color;
}