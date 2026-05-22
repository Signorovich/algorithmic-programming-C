#include <stdio.h>
#include <stdlib.h>

double sqrt(double x)
{
    if (x == 0) return 0;
    double sqrt_x = x / 2;
    for(int i = 0; i < 20; i++)
    {
        sqrt_x = 0.5 * (sqrt_x + x / sqrt_x);
    }
    return sqrt_x;
}

double arccos(double x) {
    // Для значений очень близких к 1 используем приближение
    if (x > 0.999999) {
        double y = 1.0 - x;

        return sqrt(2.0 * y) * (1.0 + y/12.0 + 3.0*y*y/160.0);
    }
    
    // Для значений очень близких к -1
    if (x < -0.999999) {
        double y = -1.0 - x;
        return 3.14159265358979323846 - sqrt(2.0 * (-y)) * (1.0 + (-y)/12.0 + 3.0*(-y)*(-y)/160.0);
    }
    
    // остальные случаи
    if (x >= 1.0) return 0;
    if (x <= -1.0) return 3.14159265358979323846;

    // рекуррентное отношение для arccos
    double sum = x;  
    double term = x;
    
    for (int i = 1; i < 30; i++) {
        term *= x * x * (2*i - 1) * (2*i - 1) / (2*i * (2*i + 1));
        sum += term;
    }
    
    return 3.14159265358979323846 / 2 - sum;
}

int main()
{
    int n;
    scanf("%d", &n);
    double *arr = (double*)malloc(n * sizeof(double)); // динамический массив n
    
    for (int i = 0; i < n; i++)
    {
        double Ax, Ay, Bx, By, Cx, Cy;
        scanf("%lf %lf %lf %lf %lf %lf", &Ax, &Ay, &Bx, &By, &Cx, &Cy);
        
        double ABx = Bx - Ax; 
        double ABy = By - Ay;
        double ACx = Cx - Ax;
        double ACy = Cy - Ay;
        
        double AB_AC = ABx * ACx + ABy * ACy; //скалярное произведение векторов

        double dlina_AB = sqrt(ABx * ABx + ABy * ABy); // длина AB
        double dlina_AC = sqrt(ACx * ACx + ACy * ACy); // длина AC
        
        double cosA = AB_AC / (dlina_AB * dlina_AC);
        double res = arccos(cosA) * 180.0 / 3.14159265358979323846;
        
        arr[i] = res;
    }
    
    for(int i = 0; i < n; i++) 
        printf("%0.20g\n", arr[i]);
    
    return 0;
}