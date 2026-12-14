package e2.comparadores;

import java.util.Comparator;

import e2.Anuncio;

public class ComparadorMetrosCuadrados implements Comparator<Anuncio> {

    @Override
    public int compare(Anuncio a1, Anuncio a2) {
        return Double.compare(a1.getMetrosCuadrados(), a2.getMetrosCuadrados());
    }
}
