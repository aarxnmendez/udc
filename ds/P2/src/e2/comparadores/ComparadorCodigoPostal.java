package e2.comparadores;

import java.util.Comparator;

import e2.Anuncio;

public class ComparadorCodigoPostal implements Comparator<Anuncio> {

    @Override
    public int compare(Anuncio a1, Anuncio a2) {
        return Comparator.nullsFirst(Comparator.<String>naturalOrder())
                .compare(a1.getCodigoPostal(), a2.getCodigoPostal());
    }
}
