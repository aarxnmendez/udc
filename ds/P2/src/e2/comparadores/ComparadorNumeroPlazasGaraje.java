package e2.comparadores;

import java.util.Comparator;

import e2.Anuncio;

public class ComparadorNumeroPlazasGaraje implements Comparator<Anuncio> {

    @Override
    public int compare(Anuncio a1, Anuncio a2) {
        return Integer.compare(a1.getNumeroPlazasGaraje(), a2.getNumeroPlazasGaraje());
    }
}
