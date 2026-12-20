#pragma once

void paleistiGiroskopa();
float nuskaitytiZaliavaKampa(
    float &giroGreitis,
    float dabartinisKampas,
    float nulioPoslinkis);
float atnaujintiKampa(
    float laikoSkirtumas,
    float dabartinisKampas,
    float nulioPoslinkis);
void nustatytiNuli(float &dabartinisKampas, float &nulioPoslinkis);
