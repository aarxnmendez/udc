package e2.comparadores;

import java.util.Comparator;

import e2.Anuncio;

public class ComparadorPrecioBase implements Comparator<Anuncio> {

    @Override
    public int compare(Anuncio a1, Anuncio a2) {
        return Double.compare(a1.getPrecioBase(), a2.getPrecioBase());
    }
}
